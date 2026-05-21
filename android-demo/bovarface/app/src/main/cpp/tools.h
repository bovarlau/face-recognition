//
// Created by bovar on 2023/03/01.
//

#ifndef BOVARFACE_TOOLS_H
#define BOVARFACE_TOOLS_H
#include <jni.h>

#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <bovar/Common/Struct.h>
using namespace std;
using namespace cv;


void draw_box(cv::Mat& img, BovarRect &box);  //对单个脸画图
void draw_points(cv::Mat &img, vector<BovarPointF> &pts);   //绘制特征点
#endif //BOVARFACE_TOOLS_H