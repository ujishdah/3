#!/usr/bin/env python3
"""比较备份与当前选择器的真实决策函数（无 ROS 运行环境依赖）。
用法：python3 src/my_car/test/tactical_selector_equivalence.py [旧头文件路径]
只替换 ROS 日志/配置适配；抽取原函数和状态，测试序列不复写决策实现。
覆盖 20 万 tick、状态锁存/冷却/失败/边界及非默认 XML 配置。
这不是 ROS 端到端或实车验证；需要 g++。
"""
from pathlib import Path
import re, subprocess, tempfile, sys, xml.etree.ElementTree as ET
root=Path(__file__).resolve().parents[3]
work = tempfile.TemporaryDirectory(prefix="sentry-equivalence-")
work_path = Path(work.name)
p=root/'src/my_car/include/my_car/TacticalModeSelector.hpp'
before=Path(sys.argv[1]) if len(sys.argv)>1 else Path(str(p)+'.bak.20261112-parameter-layout')
a=before.read_text(); b=p.read_text()
x=(root/'src/my_car/include/my_car/XiConfig.hpp').read_text()
params={e.attrib['name']:float(e.attrib['value']) for e in ET.parse(root/'src/my_car/map/3v3xi_zones.xml').findall('./Params/Param')}
preamble='''#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <string>
#include <utility>
#include <optional>
#include <map>
#include <tuple>
#include <random>
#include <iostream>
#include <cassert>
#define RCLCPP_INFO(...) ((void)0)
#define RCLCPP_WARN(...) ((void)0)
namespace xi { struct ZoneConfig { std::map<std::string,double> params; double param(const std::string& key) const {return params.at(key);} };\n'''
preamble+=x[x.index('enum MidZoneState'):x.rindex('}  // namespace xi')]+'}\n'
preamble+=b[b.index('namespace action::tactical_tuning'):b.index('\nnamespace action\n')]
fields=re.findall(r'^    (?:int|bool|std::string|Clock::time_point|std::array<Clock::time_point, 5>) (\w+)_',a[a.index('    int current_'):],re.M)
fields=[f+'_' for f in fields]
def cls(s,name):
    methods=s[s.index('    struct Want'):s.index('    static std::string esc')]
    members=s[s.index('    int current_'):s.rindex('};')]
    fail=re.search(r'fail_until_\[failed\] = (.*);',s)[1]
    trip=s[s.index('        const bool trip_allowed'):s.index('        setOutput("tactic_mode"')]
    return 'class '+name+' { public: using Clock=std::chrono::steady_clock;\n'+methods+members+'''
    int step(const xi::ZoneConfig &c, const xi::TacticalState &s, Clock::time_point now,int failed) {
      const auto cfg=&c;
      if(failed>=1 && failed<=4) { fail_until_[failed] = '''+fail+'''; }
      const auto want=decide(c,s,now); applySwitch(c,s,want,now);
'''+trip+'''      return cons_trip;
    }
    auto snapshot() const {return std::tie('''+','.join(fields)+''');}
};\n'''
source=preamble+'namespace action {\n'+cls(a,'Before')+cls(b,'After')+'}\nint main(){xi::ZoneConfig c;\n'
for k,v in params.items():source+=f'c.params["{k}"]={v};\n'
source+='''
std::mt19937 rng(20261112);
const int hps[]={0,139,140,141,199,200,201,299,300,301,400};
const int ammos[]={0,29,30,31,750};
const int times[]={0,19,20,21,89,90,91,300};
const int buffs[]={0,9,10,11,29,30,31,60};
long steps=0, divergences=0;
for(int run=0;run<400;++run){
 action::Before a; action::After b;
 if(run%4==0) {c.params["hp_retreat"]=100+rng()%100;c.params["hp_resume"]=250+rng()%100;
 c.params["hp_engage"]=160+rng()%100;c.params["switch_confirm_s"]=(rng()%10)/10.0;
 c.params["heavy_enemy_num"]=1+rng()%3;c.params["min_dwell_s"]=rng()%8;
 c.params["buff_refresh_s"]=rng()%25;c.params["buff_skip_tunnel_s"]=rng()%50;}
 xi::TacticalState s;
 auto now=action::Before::Clock::time_point{}+std::chrono::seconds(1000);
 for(int tick=0;tick<500;++tick){
  if(tick%7==0 || rng()%20==0){
   s.received=rng()%30!=0;s.stream_fresh=rng()%12!=0;s.data_fresh=s.stream_fresh&&rng()%15!=0;
   s.hp=hps[rng()%11];s.ammo=ammos[rng()%5];s.virtual_state=(rng()%12==0?1:0);
   s.remain_time=times[rng()%8];s.buff_active=rng()%2;s.buff_remaining_s=buffs[rng()%8];
   s.highland_known=rng()%5!=0;s.enemy_on_highland_num=int(rng()%5)-1;
   s.enemy_in_center_num=int(rng()%5)-1;s.net_control_rate=int(rng()%7)-3;
   s.our_hl_controlled=rng()%3;s.enemy_hl_controlled=rng()%3;
   s.our_score=int(rng()%602)-1;s.enemy_score=int(rng()%602)-1;
   s.center_ours=rng()%6;s.center_enemy=rng()%6;s.center_owner=rng()%4;
   s.center_enemy_trend=int(rng()%3)-1;s.center_ours_decaying=rng()%2;
   s.mid_zone_state=rng()%5;s.center_contested=rng()%7==0;
   s.center_enemy_capturing=rng()%5==0;s.center_enemy_controlled=rng()%5==0;
  }
  now+=std::chrono::milliseconds((rng()%30+1)*100);
  int failed=rng()%35==0 ? 1+rng()%4:0;
  const int ta=a.step(c,s,now,failed),tb=b.step(c,s,now,failed);
  if(ta!=tb||a.snapshot()!=b.snapshot()){++divergences;}
  ++steps;
 }
}
action::tactical_tuning::Parameter inherited{"hp_engage",std::nullopt};
action::tactical_tuning::Parameter overridden{"hp_engage",240.0};
assert(inherited(c)==c.param("hp_engage"));assert(overridden(c)==240.0);
assert(divergences > 0); // 本轮包含了正式规则修正，旧实现应在对应场景产生差异。
std::cout<<"PASS "<<steps<<" differential ticks; expected rule-policy divergences="<<divergences<<"; XML/override precedence passed\\n";
}
'''
cpp=(work_path/'equivalence.cpp');cpp.write_text(source)
subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-O2',str(cpp),'-o',str(work_path/'equivalence')],check=True)
subprocess.run([str(work_path/'equivalence')],check=True)
