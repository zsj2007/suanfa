#pragma once  // 用这个代替 #ifndef，不会再报错！

#include <vector>       // 必须包含，否则 std::vector 会报错
#include <opencv2/opencv.hpp>  // 必须包含，否则 cv:: 相关的都不认识

class Light {
public:
    // 构造函数声明
    Light(std::vector<cv::Point2f> corners);

    // 计算面积的函数声明
    float calculateArea();

private:
    // 成员变量声明
    std::vector<cv::Point2f> corners;
};
