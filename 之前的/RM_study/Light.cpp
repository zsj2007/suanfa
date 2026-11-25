// Light.cpp
#include "Light.h"

// 构造函数，用初始化列表更安全，也不会有红波浪
Light::Light(std::vector<cv::Point2f> corners) 
    : corners(std::move(corners)) 
{
    // 这里不用再写 this->corners = corners; 初始化列表已经搞定了
}

// 计算面积函数
float Light::calculateArea() {
    // 确保 contourArea 能被识别，头文件里已经包含了 opencv.hpp，这里不会报错
    return cv::contourArea(corners);
}
