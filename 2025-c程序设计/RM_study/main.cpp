#include <iostream>
#include "Light.h"

int main() {
    // 模拟灯条的 4 个顶点（一个 10x100 的矩形，面积应该是 1000）
    std::vector<cv::Point2f> corners = {
        cv::Point2f(0, 0),
        cv::Point2f(0, 100),
        cv::Point2f(10, 100),
        cv::Point2f(10, 0)
    };

    // 创建 Light 对象
    Light light(corners);
    // 计算面积
    float area = light.calculateArea();

    std::cout << "灯条面积：" << area << std::endl;
    return 0;
}
