#pragma once
#include <string>
#include <vector>
#include <filesystem>
#include <tinyxml2.h>
#include <iostream>
#include <ament_index_cpp/get_package_share_directory.hpp>

// 把包内相对路径（如 "map/cs.xml"）解析成实际路径：
//   1) 装好的包      -> share/my_car/map/cs.xml
//   2) 直接跑源码树  -> ./src/my_car/map/cs.xml
// 原版下面几处把 /home/rm（或 /home/zjr）的绝对路径写死了，换机器/换用户名就静默读不到地图
// （ParseMap 失败只返回空 map，不报错），行为树会一直按“没有语义区域”跑。
inline std::string myCarPackagePath(const std::string & rel)
{
    try
    {
        std::string share = ament_index_cpp::get_package_share_directory("my_car") + "/" + rel;
        if (std::filesystem::exists(share)) {
            return share;
        }
    }
    catch (const std::exception &)
    {
    }
    std::string src = "src/my_car/" + rel;
    return src;
}

struct Point {
        std::string name;
        float x;
        float y;
        std::string description;
    };

    // 定义区域结构
    struct Area {
        std::string name;
        std::vector<Point> corners;
        std::vector<Point> boundaries; 
        int radius; // 对于圆形区域
        std::string description;
    };
    
    // SemanticMap类
    class SemanticMap {
    public:
        std::vector<Point> points;
        std::vector<Area> areas;
    };
 
class XmlParser {
public:
    SemanticMap ParseMap(const std::string& filename) {
        SemanticMap map;
        tinyxml2::XMLDocument xmlDoc;
        if (xmlDoc.LoadFile(filename.c_str()) != tinyxml2::XML_SUCCESS) 
        {
            // 处理错误
            return map;
        }

        tinyxml2::XMLElement* root = xmlDoc.RootElement();                                                                                                                                                                                                                                                     
        if (root == nullptr) 
        {
            // 处理错误
            return map;
        }

        // 解析点
        tinyxml2::XMLElement* pointsElement = root->FirstChildElement("SemanticPoints");
        if (pointsElement != nullptr) {
            for (tinyxml2::XMLElement* pointElement = pointsElement->FirstChildElement("Point"); pointElement != nullptr; pointElement = pointElement->NextSiblingElement("Point")) {
                Point point;
                point.name = pointElement->Attribute("name");
                tinyxml2::XMLElement* positionElement = pointElement->FirstChildElement("Position");
                if (positionElement != nullptr) 
                {
                    point.x = std::stoi(positionElement->Attribute("x"));
                    point.y = std::stoi(positionElement->Attribute("y"));
                }
                tinyxml2::XMLElement* descriptionElement = pointElement->FirstChildElement("Description");
                if (descriptionElement != nullptr) 
                {
                    point.description = descriptionElement->GetText();
                }
                map.points.push_back(point);
            }
        }
 
        // 解析区域
        tinyxml2::XMLElement* areasElement = root->FirstChildElement("SemanticAreas");
        if (areasElement != nullptr) {
            for (tinyxml2::XMLElement* areaElement = areasElement->FirstChildElement("Area"); areaElement != nullptr; areaElement = areaElement->NextSiblingElement("Area")) {
                Area area;
                area.name = areaElement->Attribute("name");
                tinyxml2::XMLElement* boundaryElement = areaElement->FirstChildElement("Boundary");
                if (boundaryElement != nullptr) 
                {
                    for(tinyxml2::XMLElement* pointElement = boundaryElement->FirstChildElement("Point"); pointElement != nullptr; pointElement = pointElement->NextSiblingElement("Point"))
                    {
                        Point point;
                        // point.x = std::stoi(pointElement->Attribute("x"));
                        // point.y = std::stoi(pointElement->Attribute("y"));
                        point.x = pointElement->FloatAttribute("x"); // tinyxml2的正确方法
                        point.y = pointElement->FloatAttribute("y");
                        area.boundaries.push_back(point);
                    }
                }
                tinyxml2::XMLElement* descriptionElement = areaElement->FirstChildElement("Description");
                if (descriptionElement != nullptr) 
                {
                    area.description = descriptionElement->GetText();
                }
                map.areas.push_back(area);
            }
        }

        return map;
    }
};
