// XiConfig.hpp —— 3v3xi（过洞哨）共用：区域/航点/路线/阈值配置 + 态势结构体
// 配置文件默认 map/3v3xi_zones.xml（用 myCarPackagePath 解析，不写死 /home/...）。
// 坐标、区域、阈值全部集中在那个文件里，行为树 XML 只写航点/路线/参数的名字。
// 解析时做安全校验：任何航点落在禁区（高地本体、敌方补给禁区）里或离禁区不到 forbidden_margin，
// 直接抛异常让整棵树起不来 —— 宁可不跑，也不能把车往高地/补给禁区里送。
#pragma once
#include <tinyxml2.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "my_car/semantic_map.hpp"

namespace xi
{
struct Vec2
{
    double x = 0.0;
    double y = 0.0;
};

struct ZoneArea
{
    std::string name;
    std::string desc;
    bool forbidden = false;  // 航点不得落在里面（高地本体、敌方补给禁区）
    std::vector<Vec2> poly;

    // 射线法
    bool contains(double x, double y) const
    {
        bool inside = false;
        for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
            const auto & a = poly[i];
            const auto & b = poly[j];
            if ((a.y > y) != (b.y > y) && x < (b.x - a.x) * (y - a.y) / (b.y - a.y) + a.x) {
                inside = !inside;
            }
        }
        return inside;
    }

    // 点到多边形的距离（在里面为 0）
    double distanceTo(double x, double y) const
    {
        if (contains(x, y)) {return 0.0;}
        double best = 1e9;
        for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
            const double ax = poly[j].x, ay = poly[j].y, bx = poly[i].x, by = poly[i].y;
            const double dx = bx - ax, dy = by - ay;
            const double len2 = dx * dx + dy * dy;
            double t = len2 > 0 ? ((x - ax) * dx + (y - ay) * dy) / len2 : 0.0;
            t = std::clamp(t, 0.0, 1.0);
            best = std::min(best, std::hypot(x - (ax + t * dx), y - (ay + t * dy)));
        }
        return best;
    }
};

struct Waypoint
{
    std::string name;
    std::string desc;
    Vec2 p;
};

// 一条路线可以有多个走法：from 列出区域名，车在这些区域里时用这个走法；from 为空的是默认走法。
// 用来让转弯落在空地上、不贴着高地角转（Nav2 跟踪器前瞻 1~2m 会切弯），
// 以及“顺路才穿隧道”、“从敌方半场撤回一律走北边，不从敌方补给区旁边绕”。
struct RouteOption
{
    std::vector<std::string> from;
    std::vector<std::string> points;
};

struct ZoneConfig
{
    std::string path;
    std::string side = "red";
    std::map<std::string, ZoneArea> areas;
    std::map<std::string, Waypoint> waypoints;
    std::map<std::string, std::vector<RouteOption>> routes;
    std::map<std::string, double> params;

    double param(const std::string & name) const
    {
        const auto it = params.find(name);
        if (it == params.end()) {
            throw std::runtime_error("3v3xi 配置 " + path + " 缺少参数 <Param name=\"" + name + "\">");
        }
        return it->second;
    }

    const ZoneArea * area(const std::string & name) const
    {
        const auto it = areas.find(name);
        return it == areas.end() ? nullptr : &it->second;
    }

    // 按车所在区域选走法：第一个 from 命中的；都不命中用默认（from 为空）的；位姿未知也用默认
    const RouteOption & pickOption(const std::vector<RouteOption> & options, const Vec2 * pose,
                                   std::string * why) const
    {
        if (pose != nullptr) {
            for (const auto & opt : options) {
                for (const auto & a : opt.from) {
                    const auto * ar = area(a);
                    if (ar != nullptr && ar->contains(pose->x, pose->y)) {
                        if (why) {*why = "车在 " + a;}
                        return opt;
                    }
                }
            }
        }
        for (const auto & opt : options) {
            if (opt.from.empty()) {
                if (why) {*why = pose ? "默认走法" : "位姿未知，默认走法";}
                return opt;
            }
        }
        if (why) {*why = "没有默认走法，用第一个";}
        return options.front();
    }

    // spec 可以是 <Route> 的名字，也可以是用 ; 或空格隔开的航点名；pose 给了就按区域选走法
    std::vector<Waypoint> resolveRoute(const std::string & spec, const Vec2 * pose = nullptr,
                                       std::string * why = nullptr) const
    {
        std::vector<std::string> names;
        const auto r = routes.find(spec);
        if (r != routes.end()) {
            names = pickOption(r->second, pose, why).points;
        } else {
            names = splitNames(spec);
            if (why) {*why = "航点列表";}
        }
        return resolveNames(spec, names);
    }

    std::vector<Waypoint> resolveNames(const std::string & spec, const std::vector<std::string> & names) const
    {
        if (names.empty()) {
            throw std::runtime_error("3v3xi 路线为空: \"" + spec + "\"");
        }
        std::vector<Waypoint> out;
        for (const auto & n : names) {
            const auto w = waypoints.find(n);
            if (w == waypoints.end()) {
                throw std::runtime_error("3v3xi 路线 \"" + spec + "\" 里的航点 \"" + n + "\" 在 " + path +
                                         " 里没有定义");
            }
            out.push_back(w->second);
        }
        return out;
    }

    static std::vector<std::string> splitNames(const std::string & s)
    {
        std::vector<std::string> out;
        std::string cur;
        for (const char c : s) {
            if (c == ';' || c == ',' || c == ' ' || c == '\t' || c == '\n') {
                if (!cur.empty()) {out.push_back(cur);}
                cur.clear();
            } else {
                cur += c;
            }
        }
        if (!cur.empty()) {out.push_back(cur);}
        return out;
    }
};

// 所有节点都会读到的参数，加载时检查齐全
inline const std::vector<std::string> & requiredParams()
{
    static const std::vector<std::string> names = {
        "forbidden_margin", "min_route_spacing",
        "stale_timeout_s", "zone_stale_timeout_s", "replacement_confirm_s",
        "endgame_margin", "tunnel_route_verified", "cons_trip_cooldown_s",
        "trend_window_s", "highland_window_s", "highland_debounce_s",
        "hp_retreat", "hp_resume", "self_timeout_s", "self_suppress_s",
        "hp_engage", "hp_charge", "ammo_low", "heavy_enemy_num",
        "time_pressure_s", "endgame_s",
        "min_dwell_s", "switch_confirm_s", "aggressive_cooldown_s", "fail_cooldown_s",
        "buff_skip_tunnel_s", "buff_refresh_s",
        "nav_timeout_s", "pose_wait_s", "arrive_tolerance", "patrol_pause_s", "hold_open_min_s", "hold_open_max_s", "hold_north_s",
    };
    return names;
}

inline std::string resolveConfigPath(const std::string & rel_or_abs)
{
    if (!rel_or_abs.empty() && rel_or_abs[0] == '/') {return rel_or_abs;}
    return myCarPackagePath(rel_or_abs);
}

inline std::shared_ptr<ZoneConfig> parseZoneConfig(const std::string & file)
{
    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(file.c_str()) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error("3v3xi 配置读不到或格式错: " + file + " (" + doc.ErrorStr() + ")");
    }
    const auto * root = doc.FirstChildElement("XiZoneConfig");
    if (root == nullptr) {
        throw std::runtime_error("3v3xi 配置缺少根节点 <XiZoneConfig>: " + file);
    }
    auto cfg = std::make_shared<ZoneConfig>();
    cfg->path = file;
    cfg->side = root->Attribute("side") ? root->Attribute("side") : "red";
    if (cfg->side != "red" && cfg->side != "blue") {
        throw std::runtime_error("3v3xi 配置 side 只能是 red / blue: " + cfg->side);
    }
    // 蓝方：所有点绕场地中心做中心对称（场地本来就是中心对称布局）
    const double cx = root->DoubleAttribute("mirror_center_x", 6.3);
    const double cy = root->DoubleAttribute("mirror_center_y", 4.3);
    const auto place = [&](double x, double y) {
            return cfg->side == "blue" ? Vec2{2 * cx - x, 2 * cy - y} : Vec2{x, y};
        };

    if (const auto * areas = root->FirstChildElement("Areas")) {
        for (const auto * a = areas->FirstChildElement("Area"); a; a = a->NextSiblingElement("Area")) {
            ZoneArea area;
            area.name = a->Attribute("name") ? a->Attribute("name") : "";
            area.desc = a->Attribute("desc") ? a->Attribute("desc") : "";
            area.forbidden = a->BoolAttribute("forbidden", false);
            for (const auto * p = a->FirstChildElement("Point"); p; p = p->NextSiblingElement("Point")) {
                area.poly.push_back(place(p->DoubleAttribute("x"), p->DoubleAttribute("y")));
            }
            if (area.name.empty() || area.poly.size() < 3) {
                throw std::runtime_error("3v3xi 区域缺名字或少于 3 个点: " + area.name);
            }
            cfg->areas[area.name] = area;
        }
    }
    if (const auto * wps = root->FirstChildElement("Waypoints")) {
        for (const auto * w = wps->FirstChildElement("Waypoint"); w; w = w->NextSiblingElement("Waypoint")) {
            Waypoint wp;
            wp.name = w->Attribute("name") ? w->Attribute("name") : "";
            wp.desc = w->Attribute("desc") ? w->Attribute("desc") : "";
            if (wp.name.empty() || !w->Attribute("x") || !w->Attribute("y")) {
                throw std::runtime_error("3v3xi 航点缺 name/x/y");
            }
            wp.p = place(w->DoubleAttribute("x"), w->DoubleAttribute("y"));
            cfg->waypoints[wp.name] = wp;
        }
    }
    if (const auto * rs = root->FirstChildElement("Routes")) {
        for (const auto * r = rs->FirstChildElement("Route"); r; r = r->NextSiblingElement("Route")) {
            const std::string name = r->Attribute("name") ? r->Attribute("name") : "";
            if (name.empty()) {throw std::runtime_error("3v3xi 路线缺 name");}
            if (cfg->routes.count(name)) {throw std::runtime_error("3v3xi 路线重名: " + name);}
            std::vector<RouteOption> options;
            if (r->Attribute("points")) {
                options.push_back({{}, ZoneConfig::splitNames(r->Attribute("points"))});
            }
            for (const auto * o = r->FirstChildElement("Option"); o; o = o->NextSiblingElement("Option")) {
                options.push_back({ZoneConfig::splitNames(o->Attribute("from") ? o->Attribute("from") : ""),
                                   ZoneConfig::splitNames(o->Attribute("points") ? o->Attribute("points") : "")});
            }
            if (options.empty()) {throw std::runtime_error("3v3xi 路线 " + name + " 没有 points 也没有 <Option>");}
            cfg->routes[name] = options;
        }
    }
    if (const auto * ps = root->FirstChildElement("Params")) {
        for (const auto * p = ps->FirstChildElement("Param"); p; p = p->NextSiblingElement("Param")) {
            const std::string name = p->Attribute("name") ? p->Attribute("name") : "";
            if (name.empty() || !p->Attribute("value")) {
                throw std::runtime_error("3v3xi 参数缺 name/value");
            }
            cfg->params[name] = p->DoubleAttribute("value");
        }
    }

    // ---------- 校验 ----------
    for (const auto & n : requiredParams()) {cfg->param(n);}
    const double margin = cfg->param("forbidden_margin");
    for (const auto & [wname, wp] : cfg->waypoints) {
        for (const auto & [aname, area] : cfg->areas) {
            if (!area.forbidden) {continue;}
            const double d = area.distanceTo(wp.p.x, wp.p.y);
            if (d < margin) {
                std::ostringstream os;
                os << "3v3xi 航点 " << wname << " (" << wp.p.x << ", " << wp.p.y << ") 在禁区 " << aname
                   << " 里或离它只有 " << d << " m（要求 >= " << margin << " m），拒绝加载";
                throw std::runtime_error(os.str());
            }
        }
    }
    const double spacing = cfg->param("min_route_spacing");
    for (const auto & [rname, options] : cfg->routes) {
        for (const auto & opt : options) {
            for (const auto & a : opt.from) {
                if (cfg->area(a) == nullptr) {
                    throw std::runtime_error("3v3xi 路线 " + rname + " 的 from 区域 " + a + " 没有定义");
                }
            }
            const auto pts = cfg->resolveNames(rname, opt.points);  // 未定义的航点会在这里抛
            for (size_t i = 1; i < pts.size(); ++i) {
                const double d = std::hypot(pts[i].p.x - pts[i - 1].p.x, pts[i].p.y - pts[i - 1].p.y);
                // Nav2 的 RemovePassedGoals 半径 0.7m，靠太近的中间点会被直接跳过
                if (d < spacing) {
                    std::ostringstream os;
                    os << "3v3xi 路线 " << rname << " 中 " << pts[i - 1].name << " -> " << pts[i].name
                       << " 只隔 " << d << " m（要求 >= " << spacing << " m）";
                    throw std::runtime_error(os.str());
                }
            }
        }
    }
    return cfg;
}

// 同一个文件只解析一次，所有节点共用
inline std::shared_ptr<const ZoneConfig> loadZoneConfig(const std::string & rel_or_abs)
{
    static std::mutex mutex;
    static std::map<std::string, std::shared_ptr<const ZoneConfig>> cache;
    const std::string file = resolveConfigPath(rel_or_abs);
    std::lock_guard<std::mutex> lock(mutex);
    const auto it = cache.find(file);
    if (it != cache.end()) {return it->second;}
    auto cfg = parseZoneConfig(file);
    cache[file] = cfg;
    return cfg;
}

inline constexpr const char * kDefaultConfig = "map/3v3xi_zones.xml";

// ---------------- 态势 ----------------
// mid_zone_state 取值（与修改提示词一致）
enum MidZoneState
{
    MID_UNKNOWN = 0,
    MID_OUR_CONTROL = 1,      // 我方控制，或我方正在占领（进度上升）
    MID_ENEMY_CAPTURING = 2,  // 敌方正在占领(1~4)/已控制(5)/正在拆我方进度
    MID_CONTESTED = 3,        // 双方同时激活，进度冻结
    MID_NEUTRAL_DECAY = 4,    // 中立（无人或残留进度不动），或我方控制但没人踩、进度下降
};

inline const char * midZoneName(int s)
{
    switch (s) {
        case MID_OUR_CONTROL: return "我方控制";
        case MID_ENEMY_CAPTURING: return "敌方占领中";
        case MID_CONTESTED: return "争夺冻结";
        case MID_NEUTRAL_DECAY: return "中立/衰减";
        default: return "未知";
    }
}

// 分支编号 = 行为树里 ReactiveFallback 的优先级
enum TacticMode
{
    MODE_NONE = 0,
    MODE_SELF = 1,          // 自保与虚弱恢复
    MODE_CENTER = 2,        // 中央控制区紧急接管/续点
    MODE_AGGRESSIVE = 3,    // 穿洞绕后/压迫敌方半场
    MODE_CONSERVATIVE = 4,  // 己方半场/隧道口远程消耗（默认）
};

inline const char * modeName(int m)
{
    switch (m) {
        case MODE_SELF: return "1自保";
        case MODE_CENTER: return "2中央";
        case MODE_AGGRESSIVE: return "3激进";
        case MODE_CONSERVATIVE: return "4保守";
        default: return "无";
    }
}

// TacticalStateEstimator -> TacticalModeSelector 的完整态势（黑板上的 {tactical_state}）
struct TacticalState
{
    bool received = false;        // 收到过 RobotStatus
    bool stream_fresh = false;    // 裁判数据流没停更（stamp 和接收时间都在 stale_timeout_s 内）
    bool data_fresh = false;      // stream_fresh 且中央控制区数据已知
    bool center_known = false;
    bool highland_known = false;  // 两块高地控制权已知，不要求精确进度
    bool zone_fresh = false;      // zone_stamp 新鲜
    bool control_known = false;   // 三块控制区归属均已知
    bool control_rates_stable = false;
    double zone_age_s = 1e9;
    std::string source = "unknown";  // official_activation_owner / progress / unknown
    double stamp_age_s = 1e9;

    int game_process = 0;
    int hp = 0;
    int remain_time = 0;
    int ammo = 0;                 // 剩余发弹量（RobotStatus.bullets_fired）
    int virtual_state = 255;      // 0 正常 / 1 虚弱 / 255 未知

    int center_ours = -1, center_enemy = -1, center_owner = 255;
    int center_activation = 255;
    int center_ours_trend = 0, center_enemy_trend = 0;  // +1 上升 / -1 下降 / 0 不动
    int own_hl_ours = -1, own_hl_enemy = -1, own_hl_owner = 255;
    int enemy_hl_ours = -1, enemy_hl_enemy = -1, enemy_hl_owner = 255;
    int own_hl_activation = 255, enemy_hl_activation = 255;
    int our_score = -1, enemy_score = -1;  // -1 未知

    bool buff_known = false;
    bool buff_active = false;
    int buff_remaining_s = 0;

    int enemy_on_highland_num = -1;  // -1 未知
    bool enemy_on_highland_explicit = false;
    int enemy_in_center_num = -1;    // -1 未知
    int enemy_highland_active_zones = -1;
    bool center_replacement_confirmed = false;

    int ours_controlled = 0, enemy_controlled = 0;
    int our_hl_controlled = 0, enemy_hl_controlled = 0;
    int net_control_rate = 0;
    int mid_zone_state = MID_UNKNOWN;
    bool center_enemy_controlled = false;  // 敌方已控制中央（归属 2 或进度 5）
    bool center_enemy_capturing = false;   // 敌方在涨进度/拆我方进度，还没控制
    bool center_contested = false;
    bool center_ours_decaying = false;     // 我方控制但没人踩，进度在掉
};
}  // namespace xi
