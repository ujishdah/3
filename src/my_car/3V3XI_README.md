# 3v3xi —— RMUL 2027 3V3 过洞哨（控制区态势驱动）行为树

新主行为树 `xml/3v3xi.xml`：按**双方已控制区数之差（净控制速率）+ 中央控制区态势 + 血量/虚弱**在四个分支间切换。
对局在用的 `xml/3V3.xml` 没有改。坐标、区域、阈值全部在 `map/3v3xi_zones.xml`，行为树里只写名字。

## 怎么跑

```bash
# 工作区根目录（U 盘是 exFAT 不能 --symlink-install，拷到 ext4 上编，或去掉 --symlink-install）
source /opt/ros/humble/setup.bash
colcon build --symlink-install --packages-up-to rm_decision_interfaces caipan zhuanfa my_car rm_nav_bringup \
  pb_omni_pid_pursuit_controller nav2_navfn_planner
source install/setup.bash

# 只加载行为树（检查节点注册/端口，不需要仿真）
ros2 run my_car t01 --xml 3v3xi.xml --groot2-port 1671 --tick-rate 10

# 完整仿真（虚拟裁判 + 虚拟车 + Nav2 + 行为树）
source sim_env.sh
ros2 launch my_car sim_decision.launch.py stage:=all rviz:=false tree:=3v3xi.xml game_process:=4
ros2 topic echo /tactical_state          # 另一个终端（也要 source sim_env.sh）：当前分支、切换原因、态势（JSON）

# 场景验收（另一个终端，仿真起来后）
python3 tools/sim_3v3xi_scenarios.py      # 全部；或指定：self weak center contested aggressive plus1 c owner_only start
# 改了 3v3xi_zones.xml 的坐标后，先做静态检查（禁区距离、航点间距、按 Nav2 半径膨胀后的可达性、是否穿敌方补给禁区）
python3 tools/check_3v3xi_zones.py --png /tmp/3v3xi_routes.png
```

运行中改虚拟裁判（节点名 `/zhuanfa_node`），例如：
`ros2 param set /zhuanfa_node center_enemy_on true`、`center_enemy_progress 2`、`current_hp 100`、
`enemy_in_center_num 1`、`pause_publish true`（模拟停更）、`zone_report_mode owner_only`（只给中央归属）。
完整参数见 `src/caipan/config/caipan_3v3.yaml`。

## 1 改了哪些文件

| 文件 | 职责 |
|---|---|
| `src/my_car/xml/3v3xi.xml` | **新**主行为树：LoadZoneConfig → TacticalStateEstimator → CheckProgressGame → TacticalModeSelector → XiChassisMode → PoseBasedAttitudeMode → 四分支 ReactiveFallback |
| `src/my_car/map/3v3xi_zones.xml` | **新**区域（含禁区、选路分区）、航点、路线（按所在区域分走法）、全部阈值 |
| `src/my_car/include/my_car/XiConfig.hpp` | **新**配置解析 + 安全校验（航点离禁区 ≥ 0.4m、路线相邻点间距 ≥ 0.75m、必要参数齐全），态势结构体、分支/中央状态编号 |
| `src/my_car/include/my_car/XiPose.hpp` | **新**全进程共用一个 TF 监听（map→base_link） |
| `src/my_car/include/my_car/LoadZoneConfig.hpp` | **新**加载配置（出错就一直 FAILURE，车不动），参数/航点坐标写进黑板 |
| `src/my_car/include/my_car/TacticalStateEstimator.hpp` | **新**态势估计（txt 要求的全部输出端口） |
| `src/my_car/include/my_car/TacticalModeSelector.hpp` | **新**决策矩阵 + 防抖（锁存、最短驻留、确认时间、冷却、失败冷却），发 `/tactical_state` |
| `src/my_car/include/my_car/XiChassisMode.hpp` | **新**唯一的 `/mode` 发布者：分支请求的模式，隧道里强制 0 收枪头 |
| `src/my_car/include/my_car/XiNavigateRoute.hpp` | **新**按路线名走 navigate_through_poses（多中间点不停车、按区域选走法、超时、到达核对、halt 取消） |
| `src/my_car/include/my_car/XiHold.hpp` | **新**不阻塞的驻守/等待（替代会卡死整棵树的 WhileNotSuccess） |
| `src/my_car/include/my_car/SendGoalThroughSync.hpp` | 只把 `private:` 改成 `protected:`（XiNavigateRoute 继承复用），行为不变 |
| `src/my_car/src/t01.cpp` | include 并注册 6 个新节点 |
| `src/my_car/CMakeLists.txt`、`package.xml` | 加 `std_msgs` 依赖（`/tactical_state`） |
| `src/rm_decision_interfaces/msg/RobotStatus.msg` | 加 `enemy_in_center_num`（255 未知）；控制区字段上次已加 |
| `src/caipan/src/caipan_node.cpp`、`config/caipan_3v3.yaml`、`CMakeLists.txt`、`package.xml` | `enemy_in_center_num` 参数；`auto_sentry_zones`：用虚拟车位姿自动判定本机踩中央/补给区回血解除虚弱/隧道 Buff/进敌方补给禁区黄牌（闭环仿真） |
| `src/rm_nav_bringup/config/nav2_params_decision_sim.yaml` | **只改仿真**：全局代价地图 `inflation_radius` 0.1→0.55（与实车 `nav2_params_pid.yaml` 一致），原因见第 5 节 |
| `tools/sim_3v3xi_scenarios.py` | **新**仿真场景验收脚本 |
| `tools/check_3v3xi_zones.py` | **新**配置静态检查 + 路线图 |

实车串口（`rm_serial_driver`）一行没改。

## 2 新增消息字段 / 节点 / 端口

**RobotStatus.msg**（追加，默认值 = 未知）：三块区双方进度 `int8 *_progress`（-1 未知）、`uint8 *_owner`（0 中立/1 我/2 敌/3 争夺/255 未知）、
`our/enemy_control_score`（65535 未知）、`tunnel_buff_active`/`tunnel_buff_remaining_s`、`virtual_state`（0/1/255）、
`enemy_on_highland_num`（255 未知）、**`enemy_in_center_num`（本次新增，255 未知）**、`builtin_interfaces/Time stamp`。

| 节点 | 端口 |
|---|---|
| `LoadZoneConfig` | in `config` |
| `TacticalStateEstimator` | in `config`；out `net_control_rate` `mid_zone_state` `enemy_on_highland_num` `data_fresh` `tunnel_buff_active` `tunnel_buff_remaining_s` `virtual_state` `our_control_score` `enemy_control_score` `current_hp` `remain_time` `tactical_state` |
| `TacticalModeSelector` | in `config` `tactical_state`；inout `branch_failed`；out `tactic_mode` `tactic_reason` `center_case` `aggr_route` `cons_trip` `cons_trip_allowed` |
| `XiChassisMode` | in `config` `mode` `retract_area`；out `home_flag` |
| `XiNavigateRoute` | in `route` `config` `timeout_s` |
| `XiHold` | in `seconds` `min_seconds` `until` `label` |

`mid_zone_state`：0 未知 / 1 我方控制（或我方正在涨）/ 2 敌方占领中（1~4、已控 5、或在拆我方进度）/ 3 争夺冻结 / 4 中立或我方控制但没人踩在掉。
中央数据来源依次是：RobotStatus 的 0~5 进度 → `/rfid` 的“谁在踩”按规则积分（只有中央，高地标未知）→ 只有归属 → 未知。
`data_fresh` = stamp 不为 0 且 1s 内更新 + 中央数据已知；高地进度未知时净控制输出 0、不进激进（“只打中央”）。
高地敌人数：裁判给了就用；否则按规则推断（双方同踩 / 敌方进度在涨 / 非我方控制时我方进度在掉 / 敌方控制且进度不掉），1.5s 窗口 + 0.5s 去抖。

## 3 四个分支（优先级从高到低）

| 分支 | 触发 | 动作 |
|---|---|---|
| 1 自保与虚弱恢复 | 血量 < 140 或虚弱；锁存到血量 ≥ 300 且不虚弱才解除；30s 解除不了就放弃 15s | 回补给区（去不了退西侧走廊安全点），小陀螺等回血/刷卡。虚弱期间任何情况都不进中央、不过洞 |
| 2 中央控制区 | 血量 > 200 且：**A** 敌方进度 1~4 / 在拆我方进度；**争夺** 双方同踩；**C** 敌方已控且中央敌人 < 2 台、血量 > 300；**B** 中立或我方进度在掉、敌方没控高地、净控制 ≥ 0（B 刷满 5 才结束） | 从己方一侧进中央边缘（不进中心），小陀螺在两个己方侧边缘点之间来回 |
| 3 激进穿洞 | 高地数据已知、血量 > 200、弹量 > 30、非终局领先，且：敌方 ≥ 2 台在高地 / 净控制 < 0 / 控制度落后且剩余 < 90s / 净控制 ≥ 2 且控中央+高地 | Buff 剩余 ≤ 30s 且车在己方西/南侧时走“补给区→隧道→敌方开阔区→敌方后场”（顺路拿 Buff），否则直插；到了在敌方后场两点间小陀螺压迫。撤退：血量 ≤ 200、因高地敌人进来的而高地敌人数下降、净控制 ≥ 0 且中央有风险、剩余 < 20s 且领先、高地数据丢失、导航失败 |
| 4 保守（默认） | 以上都不满足；数据不新鲜/中央未知；虚弱且自保已放弃 | 开阔区架枪（盯中央和己方高地南坡道口），两点来回；Buff 快到期（< 10s）或驻守满 30s 时，数据新鲜就经补给区穿己方隧道到北侧架枪 8s 再穿回来（顺路刷 Buff）。数据不新鲜不过洞 |

防抖：中央/激进进入后至少 5s；新模式要连续成立 0.5s；退出激进后 5s 内不再进；分支执行失败（导航失败/超时/被拒）后该分支冷却 5s。
自保触发、硬退出、数据超时、虚弱不受驻留限制，立即切。每次切换打 `[决策切换] 旧 -> 新：原因`，Groot2 黑板里有 `{tactic_reason}`。

为什么不用 txt 里建议的几个现有节点：
- `CheckSemanticAreaMode`：每 tick 发 `/mode` 3 或 0，会把 `SetChassisMode` 的 4（小陀螺）盖掉；它的收枪头区 x 2.5~4.5 按 map1 实测比隧道（x 2.8~4.8）往西偏了 0.3m。改用 `XiChassisMode` 统一发布。
- `SendGoalSync` + `CheckAtPosition`：Nav2 Humble 在一个导航器还在跑时会**拒绝**另一个导航器的请求，而 SendGoalSync 被 halt 时不取消 `/goal_pose` 目标——分支一切换就会互相拒绝。统一用 through_poses，halt 时取消。
- `WhileNotSuccess`：内部 `while(true)`+sleep，会卡死整棵树，套 `Timeout` 也救不回来。改用 `XiHold` + 仲裁的超时放弃。

## 4 坐标/航点来源

`rm_nav_bringup/map/map1`（由官方 `RMUL2027_3V3_V1.0.0.STL` 生成）实测 + 规则手册图 3-5/3-6/3-8/3-9/3-10：
两块高地在 map1 里正好是手册场地坐标整体 +0.3m（四周 0.3m 围墙），所以 **map = 场地坐标 + 0.3**，场地中心 map (6.3, 4.3)；
工作台缺口在左上角 → map1 左上是红方（仿真出生点 (1.5, 7.5) 也在这里）。全部按红方写，`side="blue"` 会绕中心对称。
每个航点离障碍 ≥ 0.4m、离禁区 ≥ 0.4m；路线转弯点都放在离高地角 ≥ 1m 的空地上，进出隧道沿中线 y=7.75。
**没有在真实场地/实车定位地图上核对过**，上实车前必须在 RViz 里对一遍。

## 5 测试结果（本机，ROS 2 Humble，隔离 ROS 域 87）

- 编译：`rm_decision_interfaces caipan zhuanfa my_car rm_serial_driver pb_omni_pid_pursuit_controller nav2_navfn_planner` 全部通过，my_car 无警告。
- 树加载：`3v3xi.xml`、`3V3.xml` 都能加载，无 “not registered”/端口错误；配置加载并通过禁区校验；Ctrl+C 0.4s 内正常退出。
- 配置校验反例：把航点放到高地上、路线引用不存在的航点，都被拒绝加载；`side="blue"` 镜像正确。
- 仿真场景 `tools/sim_3v3xi_scenarios.py`：**40/40 通过**，包括：HP=100 立即自保→回补给区→回血到 300 解除；战亡→复活虚弱→虚弱期间敌方抢中央也不去→刷卡解除；
  敌方中央进度 2/HP=300→中央 A→车到后争夺冻结→敌人走后拆到 0；双方同踩 10s 分支 0 次切换；停更 1.1s 内退保守、恢复后数据新鲜；
  敌方同占两块高地→激进走隧道（隧道里 `/mode` 全是 0、过中间点最低速度 1.9~3.0 m/s 不停车、拿到 60s Buff 并倒计时）→血量 180 0.36s 内撤退；
  净控制 +1→保守并在己方半场巡航；敌控中央+重兵→激进换家、只 1 台→强冲；裁判只给中央归属→不猜高地不进激进；**全程车身没压到高地、没进敌方补给禁区**。
- `/rfid` 积分路径（裁判不给进度）：未知→保守；我方踩 1/s 涨、满 5 控制、无人衰减、敌方先拆我方、双方冻结；`/rfid` 停发→退保守。
- 回归：仿真里跑 `3V3.xml`，巡逻 3 个点和低血量回补给的 through_poses 路线都正常到达。

调试中发现并修掉的问题：
1. Nav2 决策仿真参数里全局 `inflation_radius` 0.1 < 车内切半径 0.255，代价地图没有梯度，规划路径贴着障碍 0.25m，跟踪器（前瞻 1~2m）一切弯车身就压到高地角，
   隧道里也贴着高地一侧走（实测车心离高地 0.1m）。改为 0.55（与实车 nav2_params_pid.yaml 相同）后压线采样 67→0。
2. Nav2 新目标抢占时，若车正好停在旧目标上，新目标 50ms 内就“成功”而车没动——XiNavigateRoute 现在核对终点，假成功就重发。
3. 刚启动时 TF 还没到，第一条路线用了默认走法——现在建树时就开 TF 监听，选走法前最多等 1s 位姿。

## 6 调试开关（都在仿真/配置里，实车不受影响）

- `/tactical_state`（std_msgs/String，JSON）：TacticalModeSelector 每 tick 发，关不关都不影响决策。
- 虚拟裁判 `auto_sentry_zones`（`caipan_3v3.yaml` 默认 true）：车开到哪裁判按哪结算；想全手动摆数据设 false。
- 虚拟裁判 `pause_publish` / `zone_report_mode`：模拟停更、只给归属、全未知。
- `tools/*.py` 两个脚本只读话题/改虚拟裁判参数，不碰实车。

## 7 未验证 / 需要你确认（txt“停止并询问”的几条，当前处理方式）

1. **实车目前拿不到任何控制区数据**：串口包没有这些字段，RobotStatus 里是默认“未知”，`data_fresh=false`——
   这棵树在实车上**只会自保和保守**，不会进中央/激进。要用就得下位机转发裁判 0x0101 等数据（或别的节点发 `/rfid`）；串口包没改、没核对下位机协议。
2. 官方 2027 协议到底给不给 0~5 进度/高地归属：未知。只给中央归属时自动降级“只打中央”，高地标未知。
3. 坐标：来自 map1（官方 STL）+ 手册，没在真实场地和实车定位地图上核对；实车定位地图坐标系可能和 map1 不同。
4. 隧道 Buff 来源：仿真由虚拟裁判按位姿判定；实车需要裁判字段或底盘自己记，未定。
5. `resurrection`/`remaining_energy` 不当成“虚弱”用，只看 `virtual_state`；实车协议语义未核对。
6. 控制度/击杀扣分：仿真由虚拟裁判算；实车未知时控制度为 -1，“控制度落后+时间少”这条激进条件不触发。
7. 实车 Nav2 的 robot_radius 是 0.3~0.35，隧道实际宽 0.95m，横向余量只有 0.15~0.3m，过洞路线必须在实车上慢速验证。
8. `CheckNoFireZone` 加载的是 7v7 的 `no_fire_zones.xml`，3v3 场地里永远允许开火；txt 说的“停留 3s 黄牌”其实是敌方补给禁区（R45），
   现在靠“航点不许靠近 + 从敌方半场撤回一律走北边”来避开，没有单独的禁区开火判断。
9. 蓝方（`side="blue"`）只做了镜像和校验，没在仿真里跑过（仿真出生点固定在红方）。
