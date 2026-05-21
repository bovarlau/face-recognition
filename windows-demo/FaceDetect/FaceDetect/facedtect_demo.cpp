//
// Created by bovar on 2022-12-13.
//
#define _CRT_SECURE_NO_DEPRECATE

#include <time.h>
#include <assert.h>
#include <io.h>
#include<vector>
#include <algorithm>

#include "bovar/FaceDetector.h"
#include "bovar/FaceLandmarker.h"
#include "bovar/FaceTracker.h"
#include "bovar/FaceAntiSpoofing.h"
#include "bovar/QualityAssessor.h"
#include "bovar/MaskDetector.h"
#include "bovar/FaceRecognizer.h"
#include "bovar/AgePredictor.h"
#include "bovar/GenderPredictor.h"

#include "bovar/QualityOfPoseEx.h"
#include "bovar/QualityOfPose.h"
#include "bovar/QualityOfBrightness.h"
#include "bovar/QualityOfResolution.h"
#include "bovar/QualityOfClarity.h"
#include "bovar/QualityOfIntegrity.h"
#include "bovar/QualityOfLBN.h"

#include "CVStatisticsWindow.h"
#include "putText.h"     //支持opencv显示中文


#include <opencv2/opencv.hpp>
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <iostream>
#include <ctime>

using namespace std;
using namespace cv;

//遍历文件夹
void getFiles(string path, vector<string>& files, string postfix)
{
	//文件句柄      
	intptr_t   hFile = 0;
	//文件信息      
	struct _finddata_t fileinfo;
	string p;
	if ((hFile = _findfirst(p.assign(path).append(postfix).c_str(), &fileinfo)) != -1)
	{
		do
		{
			//如果是目录,迭代之      
			//如果不是,加入列表      
			if ((fileinfo.attrib &  _A_SUBDIR))
			{
				if (strcmp(fileinfo.name, ".") != 0 && strcmp(fileinfo.name, "..") != 0)
					getFiles(p.assign(path).append("\\").append(fileinfo.name), files, postfix);
			}
			else
			{
				files.push_back(p.assign(fileinfo.name));
			}
		} while (_findnext(hFile, &fileinfo) == 0);
		_findclose(hFile);
	}
	else
		printf("error path.\n");

}
//人脸检测
/*
人脸检测返回的所有人脸是按照置信度排序的，当应用需要获取最大的人脸时，可以对检测结果进行一个`部分排序`获取出最大的人脸，
如下代码排序完成后，`faces[0]`就是最大人脸的位置。
std::partial_sort(faces.begin(), faces.begin() + 1, faces.end(), [](BovarFaceInfo a, BovarFaceInfo b) {
    return a.pos.width > b.pos.width;
});

人脸检测参数设置：
bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE     最小人脸(默认值20,该值并非严格的像素值,应用范围内越小越好,一般设置40)
bovar::FaceDetector::PROPERTY_THRESHOLD         检测器阈值(默认值是0.9，范围为[0, 1],不建议调整)
bovar::FaceDetector::PROPERTY_MAX_IMAGE_WIDTH   可检测的图像最大宽度(默认值都是2000,超过2000后，自动将图片缩小到限制的分辨率之内)
bovar::FaceDetector::PROPERTY_MAX_IMAGE_HEIGHT  可检测的图像最大高度(默认值都是2000,超过2000后，自动将图片缩小到限制的分辨率之内)
*/
int image_face_detect() {

	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 40);

	
    auto img = cv::imread("lbh_reg.jpg");
	//auto &img2 = cv::imread("3.jpg");

    // auto img = cv::imread("1.jpg");
    std::cout << "Got image: [" << img.cols << ", " << img.rows << ", " << img.channels() << "]" << std::endl;

	//FILE *fp = fopen("img_480_600_3.bin", "wb");
	//fwrite(img.data, 480 * 600 * 3,1,fp);
	//fclose(fp);


    BovarImageData simg;
    simg.height = img.rows;
    simg.width = img.cols;
    simg.channels = img.channels();
    simg.data = img.data;
    
	//unsigned char data_buf[480 * 600 * 3] = {0};
	//FILE *fp = fopen("img_480_600_3.bin", "rb");
	//fread(data_buf, 480 * 600 * 3, 1, fp);
	//fclose(fp);
	//simg.data = data_buf;

	clock_t startTime, endTime;
	startTime = clock();//计时开始

    auto faces = FD.detect(simg);

	endTime = clock();//计时结束
	std::cout << "The run time is: " << (double)(endTime - startTime) / CLOCKS_PER_SEC << "s" << std::endl;

    std::cout << faces.size << std::endl;

	//Face Rect[121,154,253,318]
    for (int i = 0; i < faces.size; ++i) {
        auto &face = faces.data[i];
        auto &pos = face.pos;

		std::cout << "Face Rect: [" << pos.x << ", " << pos.y << ", " << pos.width << ", " << pos.height << "]" << std::endl;
        cv::rectangle(img, cv::Rect(pos.x, pos.y, pos.width, pos.height), CV_RGB(0, 128, 128), 3);
    }

    cv::imshow("FaceBoxes", img);

    auto key = cv::waitKey();

    return 0;
}

int image_face_landmark()
{
	bovar::ModelSetting FL_model;
	FL_model.append("model/face_landmarker_pts5.bin");

	//bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	//int id = 0;
	//bovar::ModelSetting FL_model("model/face_landmarker_pts5.bin", device, id);

	bovar::FaceLandmarker FL(FL_model);

	auto img = cv::imread("lbh_reg.jpg");
	std::cout << "Got image: [" << img.cols << ", " << img.rows << ", " << img.channels() << "]" << std::endl;
	bovar::Rect face(92, 107, 179, 232);

	BovarImageData image;
	image.height = img.rows;
	image.width = img.cols;
	image.channels = img.channels();
	image.data = img.data;

	auto points = FL.mark(image, face);

	int N = 100;
	std::cout << "Compute " << N << " times. " << std::endl;

	for (int i = 0; i < N; ++i)
	{
		if (i % 10 == 0) std::cout << '.' << std::flush;
		
		auto _ = FL.mark(image, face);
		
	}
	std::cout << std::endl;
	

	for (auto &point : points) {
		std::cout << "[" << point.x << ", " << point.y << "]" << std::endl;
		cv::circle(img, cv::Point(point.x, point.y), 2, CV_RGB(128, 255, 128), -1);
	}

	cv::imshow("FaceLandmark", img);
	cv::waitKey();
	return 0;
}

//单帧活体检测,调用Predict接口
int image_face_antispoof_byframe()
{
	int device_id = 0;
	std::string ModelPath = "./model/";


	bovar::ModelSetting anti_setting;
	anti_setting.set_device(bovar::ModelSetting::CPU);
	anti_setting.append("./model/fas_first.bin");
	//anti_setting.append("./model/fas_second.bin");


	bovar::FaceAntiSpoofing processor(anti_setting);
	processor.SetThreshold(0.3, 0.90);    // 设置默认阈值，另外一组阈值为(0.7, 0.55)


	bovar::ModelSetting FD_model;
	FD_model.append(ModelPath + "face_detector.bin");
	FD_model.set_device(bovar::ModelSetting::CPU);
	FD_model.set_id(device_id);

	bovar::ModelSetting PD_model;
	PD_model.append(ModelPath + "face_landmarker_pts5.bin");
	PD_model.set_device(bovar::ModelSetting::CPU);
	PD_model.set_id(device_id);


	bovar::FaceDetector fd(FD_model); //人脸检测的初始化

	bovar::FaceLandmarker FL(PD_model); //关键点检测模型初始化

	auto img = cv::imread("lbh_antispoof.jpg");
	std::cout << "Got image: [" << img.cols << ", " << img.rows << ", " << img.channels() << "]" << std::endl;

	BovarImageData image;
	image.height = img.rows;
	image.width = img.cols;
	image.channels = img.channels();
	image.data = img.data;

	// 从外部进行人脸检测和特征点定位
	auto faces = fd.detect(image);
	std::cout << "faces.size:" << faces.size << std::endl;
	if (faces.size == 1)
	{
		auto &face = faces.data[0].pos;

		cv::Scalar color;
		color = CV_RGB(0, 255, 0);

		std::vector<BovarPointF> points(FL.number());
		FL.mark(image, face, points.data());

		clock_t startTime, endTime;
		startTime = clock();//计时开始

		//基于单帧的活体检测
		auto status = processor.Predict(image, face, points.data());
		endTime = clock();//计时结束
	    std::cout << "image face antispoof by frame time is: " << (double)(endTime - startTime) / CLOCKS_PER_SEC << "s" << std::endl;

		std::string stateOfTheFace;
		switch (status)
		{
			case bovar::FaceAntiSpoofing::SPOOF:
				stateOfTheFace = "spoof";
				color = CV_RGB(255, 0, 0);
				break;
			case bovar::FaceAntiSpoofing::REAL:
				stateOfTheFace = "real";
				std::cout << "real" << std::endl;

				color = CV_RGB(0, 255, 0);
				break;
			case bovar::FaceAntiSpoofing::FUZZY:
				// stateOfTheFace = "fuzzy";
				break;
			case bovar::FaceAntiSpoofing::DETECTING:
				// stateOfTheFace = "detecting";
				break;
		}
		float clarity;
		float reality;

		processor.GetPreFrameScore(&clarity, &reality);

		std::cout << ", Status = " << status <<", Clarity = " << clarity << ", Reality = " << reality << std::endl;

		cv::putText(img, stateOfTheFace, cv::Point(face.x, face.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1, color, 2);

		rectangle(img, cv::Rect(face.x, face.y, face.width, face.height), color, 2, 8, 0);

	}
	else
	{
		for (int i = 0; i < faces.size; i++)
		{
			auto face = faces.data[i].pos;
			rectangle(img, cv::Rect(face.x, face.y, face.width, face.height), cv::Scalar(255, 0, 0), 2, 8, 0); //画人脸检测框
		}

	}
	
	cv::imshow("DetectLiveByFrame", img);
	cv::waitKey();
	return 0;
}

int video_face_antispoof_byframe()
{
    int  count_frame = 0; 
	bool isFirst = true;

	int device_id = 0;
	std::string ModelPath = "./model/";


	bovar::ModelSetting anti_setting;
	anti_setting.set_device(bovar::ModelSetting::CPU);
	anti_setting.append("./model/fas_first.bin");
	//anti_setting.append("./model/fas_second.bin");


	bovar::FaceAntiSpoofing processor(anti_setting);
	processor.SetThreshold(0.3, 0.90);    // 设置默认阈值，另外一组阈值为(0.7, 0.55)


	bovar::ModelSetting FD_model;
	FD_model.append(ModelPath + "face_detector.bin");
	FD_model.set_device(bovar::ModelSetting::CPU);
	FD_model.set_id(device_id);

	bovar::ModelSetting PD_model;
	PD_model.append(ModelPath + "face_landmarker_pts5.bin");
	PD_model.set_device(bovar::ModelSetting::CPU);
	PD_model.set_id(device_id);


	bovar::FaceDetector fd(FD_model); //人脸检测的初始化

	bovar::FaceLandmarker FL(PD_model); //关键点检测模型初始化


	cv::Mat frame;
	cv::Mat origin;
	VideoCapture capture(0); //打开视频文件

	if (!capture.isOpened())       //检测是否正常打开:成功打开时，isOpened返回ture
		std::cout << "fail to open!" << std::endl;
	while (true)
	{
		if (!capture.read(frame))
		{
			std::cout << "can not read any frame" << std::endl;
			break;
		}
		count_frame++;
		flip(frame, frame, 1);         //左右旋转摄像头，使电脑中图像和人的方向一致
		if (frame.channels() == 4)     //如果为4通道则转为3通道的rgb图像
		{
			cv::cvtColor(frame, frame, CV_RGBA2BGR);
		}

		origin = frame.clone();

		BovarImageData image;
		image.height = frame.rows;
		image.width = frame.cols;
		image.channels = frame.channels();
		image.data = frame.data;

		// 从外部进行人脸检测和特征点定位
		auto faces = fd.detect(image);
		std::cout << "faces.size:" << faces.size << std::endl;
		if (faces.size == 1)
		{
			auto &face = faces.data[0].pos;

			cv::Scalar color;
			color = CV_RGB(0, 255, 0);

			std::vector<BovarPointF> points(FL.number());
			FL.mark(image, face, points.data());

			clock_t startTime, endTime;
			startTime = clock();//计时开始
			//基于视频的活体检测
			auto status = processor.Predict(image, face, points.data());
			endTime = clock();//计时结束
			std::cout << "video face antispoof by frame time is: " << (double)(endTime - startTime) / CLOCKS_PER_SEC << "s" << std::endl;

			std::string stateOfTheFace;
			switch (status)
			{
			case bovar::FaceAntiSpoofing::SPOOF:
				stateOfTheFace = "spoof";
				color = CV_RGB(255, 0, 0);
				break;
			case bovar::FaceAntiSpoofing::REAL:
				stateOfTheFace = "real";
				std::cout << "real" << std::endl;

				color = CV_RGB(0, 255, 0);
				break;
			case bovar::FaceAntiSpoofing::FUZZY:
				// stateOfTheFace = "fuzzy";
				break;
			case bovar::FaceAntiSpoofing::DETECTING:
				// stateOfTheFace = "detecting";
				break;
			}
			float clarity;
			float reality;

			processor.GetPreFrameScore(&clarity, &reality);

			std::cout << " Frame_No = " << count_frame << ", Status = " << status <<", Clarity = " << clarity << ", Reality = " << reality << std::endl;

			cv::putText(frame, stateOfTheFace, cv::Point(face.x, face.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1, color, 2);

			rectangle(frame, cv::Rect(face.x, face.y, face.width, face.height), color, 2, 8, 0);

		}
		else
		{
			for (int i = 0; i < faces.size; i++)
			{
				auto face = faces.data[i].pos;
				rectangle(frame, cv::Rect(face.x, face.y, face.width, face.height), cv::Scalar(255, 0, 0), 2, 8, 0); //画人脸检测框
			}

		}

		cv::imshow("FaceAntiSpoofing", frame);   //显示视频
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");

	return 0;
}


int video_face_mask_detect()
{
	bovar::ModelSetting setting;
	setting.set_device(BOVAR_DEVICE_CPU);
	setting.append("model/mask_detector.bin");
	bovar::v2::MaskDetector MD(setting);


	bovar::ModelSetting setting2;
	setting2.set_device(BOVAR_DEVICE_CPU);
	setting2.append("model/face_detector.bin");
	bovar::FaceDetector FD(setting2);
	//FD.set(bovar::FaceDetector::PROPERTY_THRESHOLD, 0.7);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 80);


	cv::VideoCapture capture(0);
	cv::Mat frame;
	cv::Mat canvas;

	float score = 0;
	while (capture.isOpened())
	{
		capture >> frame;
		if (!frame.data) continue;
		cv::flip(frame, canvas, 1);

		BovarImageData simg;
		simg.height = frame.rows;
		simg.width = frame.cols;
		simg.channels = frame.channels();
		simg.data = frame.data;
		auto infos = FD.detect(simg);

		int line_width = 4;
		//std::cout << "size:" << infos.size  << "width:" << simg.width << ",height:" << simg.height << ",channels:" << simg.channels << std::endl;
		std::ostringstream oss;
		for (int i = 0; i<infos.size; i++)
		{
			float scale = infos.data[i].pos.width / 300.0;
			float line = 30;
			cv::rectangle(canvas, cv::Rect(canvas.cols - infos.data[i].pos.x - infos.data[i].pos.width, infos.data[i].pos.y,
				infos.data[i].pos.width, infos.data[i].pos.height), cv::Scalar(128, 0, 0), scale * line_width);
			float score = 0;

			bool mask = MD.detect(simg, infos.data[i].pos, &score);

			oss.str("");
			oss << "score:  " << (score >= 0 ? " " : "") << score;
			cv::putText(canvas, oss.str(), cv::Point(canvas.cols - infos.data[i].pos.x - infos.data[i].pos.width, infos.data[i].pos.y - 10 * scale), 0, scale, cv::Scalar(0, 128, 0), scale * line_width);
		}

		cv::imshow("Face Mask Detect", canvas);
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");
	
	return 0;
}
//年龄,性别
int video_face_attribute()
{
	int device_id = 0;
	std::string ModelPath = "./model/";
	bovar::ModelSetting FD_model;
	FD_model.append(ModelPath + "face_detector.bin");
	FD_model.set_device(bovar::ModelSetting::CPU);
	FD_model.set_id(device_id);

	bovar::ModelSetting PD_model;
	PD_model.append(ModelPath + "face_landmarker_pts5.bin");
	PD_model.set_device(bovar::ModelSetting::CPU);
	PD_model.set_id(device_id);


	bovar::FaceDetector FD(FD_model); //人脸检测的初始化

	bovar::FaceLandmarker FL(PD_model); //关键点检测模型初始化
	
	//年龄模型
	const char* model_age = "./model/age_predictor.bin";
	bovar::ModelSetting age_setting(model_age);
	bovar::AgePredictor AP(age_setting);
	//性别模型
	const char* model_gender = "./model/gender_predictor.bin";
	bovar::ModelSetting gender_setting(model_gender);
	bovar::GenderPredictor GP(gender_setting);

	cv::VideoCapture vc(0);
	cv::Mat frame;
	cv::Mat canvas;


	while (vc.isOpened())
	{
		if (cv::waitKey(33) >= 0) break;

		vc >> frame;
		if (!frame.data) continue;
		cv::flip(frame, canvas, 1);

		BovarImageData simg;
		simg.height = frame.rows;
		simg.width = frame.cols;
		simg.channels = frame.channels();
		simg.data = frame.data;

		auto infos = FD.detect(simg);

		int line_width = 4;

		std::ostringstream oss;
		for (int i = 0; i<infos.size; i++)
		{
			float scale = infos.data[i].pos.width / 300.0;
			float line = 30;
			cv::rectangle(canvas, cv::Rect(canvas.cols - infos.data[i].pos.x - infos.data[i].pos.width, infos.data[i].pos.y,
				infos.data[i].pos.width, infos.data[i].pos.height), cv::Scalar(128, 0, 0), scale * line_width);

			BovarPointF points[5];
			FL.mark(simg, infos.data[i].pos, points);

			int age;
			AP.PredictAgeWithCrop(simg, points, age);

			bovar::GenderPredictor::GENDER gender;
			GP.PredictGenderWithCrop(simg, points, gender);


			oss.str("");
			oss << "年龄: " << age;
			if(gender == 0)
				oss << "  性别: 男";     //0 - male, 1 - female
			else
				oss << "  性别: 女";     //0 - male, 1 - female

			//cv::putText(canvas, oss.str(), cv::Point(canvas.cols - infos.data[i].pos.x - infos.data[i].pos.width, infos.data[i].pos.y - 10 * scale), 0, scale, cv::Scalar(0, 128, 0), scale * line_width);
			putTextZH(canvas, oss.str().c_str(), cv::Point(canvas.cols - infos.data[i].pos.x - infos.data[i].pos.width, infos.data[i].pos.y - 10 * scale), Scalar(0, 128, 0), 30, "华文行楷");

		}

		cv::imshow("Face Attribute", canvas);
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");

	return 0;
}
int video_face_quality()
{
	bovar::FaceDetector FD(bovar::ModelSetting("./model/face_detector.bin"));

	bovar::FaceLandmarker PD(bovar::ModelSetting("./model/face_landmarker_pts5.bin"));

	bovar::ModelSetting posemodel;
	posemodel.set_device(BOVAR_DEVICE_CPU);
	posemodel.set_id(0);
	posemodel.append("./model/pose_estimation.bin");

	bovar::QualityOfPoseEx *poseex = new bovar::QualityOfPoseEx(posemodel);
	poseex->set(bovar::QualityOfPoseEx::YAW_LOW_THRESHOLD, 20);
	poseex->set(bovar::QualityOfPoseEx::YAW_HIGH_THRESHOLD, 10);

	poseex->set(bovar::QualityOfPoseEx::PITCH_LOW_THRESHOLD, 20);
	poseex->set(bovar::QualityOfPoseEx::PITCH_HIGH_THRESHOLD, 10);


	bovar::ModelSetting lbnmodel;
	lbnmodel.set_device(BOVAR_DEVICE_CPU);
	lbnmodel.set_id(0);

	lbnmodel.append("./model/quality_lbn.bin");
	bovar::QualityOfLBN lbn(lbnmodel);
	lbn.set(bovar::QualityOfLBN::PROPERTY_BLUR_THRESH, 0.80);
	bovar::ModelSetting setting3;
	setting3.set_id(0);
	setting3.set_device(BOVAR_DEVICE_CPU);

	setting3.append("./model/face_landmarker_pts68.bin");
	bovar::FaceLandmarker PD68(setting3);

	bovar::ModelSetting setting4;
	setting4.set_device(BOVAR_DEVICE_CPU);
	setting4.set_id(0);
	setting4.append("./model/face_landmarker_mask_pts5.bin");
	bovar::FaceLandmarker FL(setting4);


	bovar::QualityAssessor qa;
	qa.add_rule(bovar::INTEGRITY);
	qa.add_rule(bovar::RESOLUTION);
	qa.add_rule(bovar::BRIGHTNESS);
	qa.add_rule(bovar::CLARITY);
	qa.add_rule(bovar::POSE);

	qa.add_rule(bovar::POSE_EX, poseex, true);


	CVStatisticsWindow evstat;

	
	//evstat.set_color(getrgb(strcolor));
	
	evstat.add_name("POSE", -1);
	evstat.add_name("CLARITY", -1);
	evstat.add_name("INTEGRITY", -1);
	evstat.add_name("RESOLUTION", -1);
	evstat.add_name("BRIGHTNESS", -1);

	evstat.add_name("POSE_EX", -1);
	//////////////////////////

	int landmark_num = FL.number();
	std::vector<BovarPointF> landmarks;
	landmarks.resize(landmark_num);
	std::vector<int> masks;
	masks.resize(landmark_num);

	//static cv::Scalar blue(255, 0, 0);
	static cv::Scalar green(0, 255, 0);
	static cv::Scalar red(0, 0, 255);


	cv::VideoCapture capture(0);
	cv::Mat mat;
	while (capture.isOpened())
	{
		capture >> mat;
		if (!mat.isContinuous()) break;

		BovarImageData image;
		image.width = mat.cols;
		image.height = mat.rows;
		image.channels = mat.channels();
		image.data = mat.data;

		auto face_array = FD.detect(image);

		if (face_array.size == 0)
		{
			evstat.set_value("BRIGHTNESS", -1);
			evstat.set_value("RESOLUTION", -1);
			evstat.set_value("CLARITY", -1);
			evstat.set_value("INTEGRITY", -1);
			evstat.set_value("POSE", -1);
			evstat.set_value("POSE_EX", -1);

			evstat.set_light_value(-1);
			evstat.set_blur_value(-1);
			evstat.set_noise_value(-1);
			std::vector<int> tmpmask;
			tmpmask.resize(5, -1);
			evstat.set_mask_values(tmpmask);

		}

		for (int i = 0; i < face_array.size; ++i)
		{
			if (i>0)
			{
				break;
			}
			BovarRect& face = face_array.data[i].pos;
			BovarPointF points[5];

			PD.mark(image, face, points);

			qa.feed(image, face, points, 5);
			auto result1 = qa.query(bovar::BRIGHTNESS);
			auto result2 = qa.query(bovar::RESOLUTION);
			auto result3 = qa.query(bovar::CLARITY);
			auto result4 = qa.query(bovar::INTEGRITY);
			auto result5 = qa.query(bovar::POSE);

			auto result = qa.query(bovar::POSE_EX);

			evstat.set_value("BRIGHTNESS", (int)result1.level);
			evstat.set_value("RESOLUTION", (int)result2.level);
			evstat.set_value("CLARITY", (int)result3.level);
			evstat.set_value("INTEGRITY", (int)result4.level);
			evstat.set_value("POSE", (int)result5.level);
			evstat.set_value("POSE_EX", (int)result.level);

			BovarPointF points2[68];
			memset(points2, 0, sizeof(BovarPointF) * 68);

			PD68.mark(image, face, points2);
			int light, blur, noise;
			light = blur = noise = -1;

			lbn.Detect(image, points2, &light, &blur, &noise);
			evstat.set_light_value(light);
			evstat.set_blur_value(blur);
			evstat.set_noise_value(noise);

			FL.mark(image, face, landmarks.data(), masks.data());
			evstat.set_mask_values(masks);

			cv::rectangle(mat, cv::Rect(face.x, face.y, face.width, face.height), red, 2);

			for (int m = 0; m<masks.size(); m++)
			{
				auto &point = landmarks[m];
				cv::circle(mat, cv::Point(point.x, point.y), 3, (masks[m] ? red : green), -1);
			}
		}

		evstat.update();
		cv::imshow("Face Quality", mat);
		evstat.imshow("stat");
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}

	if (poseex) delete poseex;
	system("pause");

	return 0;
}
int video_face_track()
{
	VideoCapture cap(0);
	if (!cap.isOpened())
	{
		printf("Camera can't be opened!\n");
		return 0;
	}

	// 获取输入流的长宽
	int video_width = static_cast<int>(cap.get(CV_CAP_PROP_FRAME_WIDTH));
	int video_height = static_cast<int>(cap.get(CV_CAP_PROP_FRAME_HEIGHT));


	// 注意这里要设置视频输入的大小
	bovar::FaceTracker tracker(bovar::ModelSetting("model/face_detector.bin"), video_width, video_height);


	cv::Mat img;
	int frameID = 0;

	while (cap.isOpened())
	{
		cap >> img;
		//mat = mat.clone();
		//if (!mat.data) break;

		BovarImageData simage;
		simage.width = img.cols;
		simage.height = img.rows;
		simage.channels = img.channels();
		simage.data = img.data;

		auto sinfos = tracker.Track(simage);
		std::vector<BovarTrackingFaceInfo> result(sinfos.data, sinfos.data + sinfos.size);

		/*
		* PID 是跟踪赋予的 ID，相同的 ID 表示在视频内是同一个人
		* pos 是人脸的位置
		*/
		for (auto &face : result)
		{
			cv::Scalar color = cv::Scalar(255, 0, 0);
			cv::rectangle(img, cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height), color, 3);
			std::ostringstream oss;
			oss << "PID: " << face.PID;
			cv::putText(img, oss.str(), cv::Point(face.pos.x, face.pos.y - 5), cv::FONT_HERSHEY_DUPLEX, 1, cv::Scalar(0, 255, 3), 3);
			std::cout << "PID(" << face.PID << ") at (" << face.pos.x << ", " << face.pos.y << ", " << face.pos.width << ", " << face.pos.height << ") ";
		}

		std::cout << std::endl;
		cv::imshow("Tracker", img);

		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
		++frameID;
	}
	system("pause");

	return 0;
}
//活体检测
/*
活体检测结合了两个方法，`全局活体检测`(fas_second.bin)和`局部活体检测`(fas_first.bin)。
`全局活体检测`就是对图片整体做检测，主要是判断是否出现了活体检测潜在的攻击介质，如手机、平板、照片等等。
`局部活体检测`是对具体人脸的成像细节通过算法分析，区别是一次成像和二次成像，如果是二次成像则认为是出现了攻击。
调用有两种模式，一个是单帧识别(bovar::FaceAntiSpoofing::Predict)，另外就是视频识别(bovar::FaceAntiSpoofing::PredictVideo)

设置识别阈值：SetThreshold( float clarity, float reality );
默认为`(0.3, 0.8)`。活体识别时，如果清晰度(clarity)低的话，就会直接返回`FUZZY`。清晰度满足阈值，则判断真实度（`reality`），
超过阈值则认为是真人，低于阈值是攻击。在视频识别模式下，会计算视频帧数内的平均值再跟帧数比较。两个阈值都符合，越高的话，
越是严格。

设置视频帧数：SetVideoFrameCount( int32_t number );
默认为10，当在`PredictVideo`模式下，输出帧数超过这个`number`之后，就可以输出识别结果。这个数量相当于多帧识别结果融合的
帧数。当输入的帧数超过设定帧数的时候，会采用滑动窗口的方式，返回融合的最近输入的帧融合的识别结果。一般来说，
在10以内，帧数越多，结果越稳定，相对性能越好，但是得到结果的延时越高。
*/
int video_face_antispoof()
{
    int  count_frame = 0; 
	bool isFirst = true;

	int device_id = 0;
	std::string ModelPath = "./model/";


	bovar::ModelSetting anti_setting;
	anti_setting.set_device(bovar::ModelSetting::CPU);
	anti_setting.append("./model/fas_first.bin");
	anti_setting.append("./model/fas_second.bin");


	bovar::FaceAntiSpoofing processor(anti_setting);
	processor.SetThreshold(0.3, 0.90);    // 设置默认阈值，另外一组阈值为(0.7, 0.55)


	bovar::ModelSetting FD_model;
	FD_model.append(ModelPath + "face_detector.bin");
	FD_model.set_device(bovar::ModelSetting::CPU);
	FD_model.set_id(device_id);

	bovar::ModelSetting PD_model;
	PD_model.append(ModelPath + "face_landmarker_pts5.bin");
	PD_model.set_device(bovar::ModelSetting::CPU);
	PD_model.set_id(device_id);


	bovar::FaceDetector fd(FD_model); //人脸检测的初始化

	bovar::FaceLandmarker FL(PD_model); //关键点检测模型初始化


	cv::Mat frame;
	cv::Mat origin;
	VideoCapture capture(0); //打开视频文件

	if (!capture.isOpened())       //检测是否正常打开:成功打开时，isOpened返回ture
		std::cout << "fail to open!" << std::endl;
	while (true)
	{
		if (!capture.read(frame))
		{
			std::cout << "can not read any frame" << std::endl;
			break;
		}
		count_frame++;
		flip(frame, frame, 1);         //左右旋转摄像头，使电脑中图像和人的方向一致
		if (frame.channels() == 4)     //如果为4通道则转为3通道的rgb图像
		{
			cv::cvtColor(frame, frame, CV_RGBA2BGR);
		}

		origin = frame.clone();

		BovarImageData image;
		image.height = frame.rows;
		image.width = frame.cols;
		image.channels = frame.channels();
		image.data = frame.data;

		// 从外部进行人脸检测和特征点定位
		auto faces = fd.detect(image);
		std::cout << "faces.size:" << faces.size << std::endl;
		if (faces.size == 1)
		{
			auto &face = faces.data[0].pos;

			cv::Scalar color;
			color = CV_RGB(0, 255, 0);

			std::vector<BovarPointF> points(FL.number());
			FL.mark(image, face, points.data());

			clock_t startTime, endTime;
			startTime = clock();//计时开始
			//基于视频的活体检测
			auto status = processor.PredictVideo(image, face, points.data());
			
			endTime = clock();//计时结束
			std::cout << "video face antispoof  time is: " << (double)(endTime - startTime) / CLOCKS_PER_SEC << "s" << std::endl;

			std::string stateOfTheFace;
			switch (status)
			{
			case bovar::FaceAntiSpoofing::SPOOF:
				stateOfTheFace = "spoof";
				color = CV_RGB(255, 0, 0);
				break;
			case bovar::FaceAntiSpoofing::REAL:
				stateOfTheFace = "real";
				std::cout << "real" << std::endl;

				color = CV_RGB(0, 255, 0);
				break;
			case bovar::FaceAntiSpoofing::FUZZY:
				// stateOfTheFace = "fuzzy";
				break;
			case bovar::FaceAntiSpoofing::DETECTING:
				// stateOfTheFace = "detecting";
				break;
			}
			float clarity;
			float reality;

			processor.GetPreFrameScore(&clarity, &reality);

			std::cout << " Frame_No = " << count_frame << ", Status = " << status <<", Clarity = " << clarity << ", Reality = " << reality << std::endl;

			cv::putText(frame, stateOfTheFace, cv::Point(face.x, face.y - 10), cv::FONT_HERSHEY_SIMPLEX, 1, color, 2);

			rectangle(frame, cv::Rect(face.x, face.y, face.width, face.height), color, 2, 8, 0);

		}
		else
		{
			for (int i = 0; i < faces.size; i++)
			{
				auto face = faces.data[i].pos;
				rectangle(frame, cv::Rect(face.x, face.y, face.width, face.height), cv::Scalar(255, 0, 0), 2, 8, 0); //画人脸检测框
			}

		}

		cv::imshow("FaceAntiSpoofing", frame);   //显示视频
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");

	return 0;
}

//从图片路径提取特征
/*特征提取过程可以分为两个步骤：
1. 根据人脸5个关键点裁剪出`人脸区域`； 2. 将`人脸区域`输入特征提取网络提取特征。
这两个步骤可以分开调用，也可以独立调用。两个步骤分别对应`bovar::FaceRecognizer`的`CropFaceV2`和`ExtractCroppedFace`。
也可以用`Extract`方法一次完成两个步骤的工作。在一些特殊的情况下，需要将特征提取分开两步进行，比如前端裁剪处理图片，
服务器进行特征提取和对比
*/
bool extract_feature_image(const bovar::FaceDetector &FD,
	const bovar::FaceLandmarker &FL,
	const bovar::FaceRecognizer &FR,
	std::string image_path,
	float* feature)
{
	cv::Mat img = cv::imread(image_path);
	BovarImageData simg;
	simg.height = img.rows;
	simg.width = img.cols;
	simg.channels = img.channels();
	simg.data = img.data;

	auto faces = FD.detect(simg);

	if (faces.size <= 0)
	{
		std::cout << "no face detected in" << image_path << std::endl;
		return false;
	}
	
	//找出最大人脸, 还可以调用检测函数detect_v2返回向量再排序
	int maxface_index = 0;
	int maxface_width = 0;
	if (faces.size > 1)
	{
		//std::partial_sort(faces.data.begin(), faces.data.begin() + 1, faces.data.end(), [](BovarFaceInfo a, BovarFaceInfo b) {
    	//	return a.pos.width > b.pos.width;
		//});
		for (int i = 0; i < faces.size; i++)
		{
				if (maxface_width < faces.data[i].pos.width)
				{
					maxface_width = faces.data[i].pos.width;
					maxface_index = i;
				}
		}
	}
	
	BovarPointF points[5];
	//FL.mark(simg, faces.data[0].pos, points);
	FL.mark(simg, faces.data[maxface_index].pos, points);

	FR.Extract(simg, points, feature);

	return true;
}

//从图片数据提取特征
void extract_feature_imagedata(const bovar::FaceLandmarker &FL,
	const bovar::FaceRecognizer &FR,
	const bovar::ImageData image_data,
	const BovarRect &pos,
	float* feature)
{
	BovarPointF points[5];
	FL.mark(image_data, pos, points);

	FR.Extract(image_data, points, feature);
}



//两张图片比对 1:1比对
int image_face_compare()
{
	bovar::ModelSetting fd_setting;
	fd_setting.set_device(BOVAR_DEVICE_CPU);
	fd_setting.append("model/face_detector.bin");
	bovar::FaceDetector FD(fd_setting);

	bovar::ModelSetting fl_setting;
	fl_setting.set_device(BOVAR_DEVICE_CPU);
	fl_setting.append("model/face_landmarker_pts5.bin");
	bovar::FaceLandmarker FL(fl_setting);

	bovar::ModelSetting fr_setting;
	fr_setting.set_id(0);
	fr_setting.append("model/face_recognizer.bin");
	fr_setting.set_device(BOVAR_DEVICE_CPU);
	bovar::FaceRecognizer FR(fr_setting);

	std::shared_ptr<float> feature1(new float[FR.GetExtractFeatureSize()]);
	std::shared_ptr<float> feature2(new float[FR.GetExtractFeatureSize()]);

	extract_feature_image(FD, FL, FR, "lbh_reg.jpg", feature1.get());
	extract_feature_image(FD, FL, FR, "lbh_com.jpg", feature2.get());

	//print fea1 float
	for(int i = 0; i < 512; i++)
	{
		std::cout << *(feature2.get()+i) << std::endl;
	}

	float sim = FR.CalculateSimilarity(feature1.get(), feature2.get());
    std::cout << "feature size is " << FR.GetExtractFeatureSize() << std::endl;
	std::cout << "face's similarity in lbh_reg.jpg and lbh_com.jpg is " << sim << std::endl;

	return 0;
}

// Custom comparator function for descending order
bool descend_sort(float a, float b) {
    return a > b;
}

//图片匹配  1:N, 测试大小模型,输出top 10相似度
int image_face_match()
{
	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);
	bovar::ModelSetting FL_model("model/face_landmarker_pts5.bin", device, id);
	//bovar::ModelSetting FR_model("model/face_recognizer.bin", device, id);
	bovar::ModelSetting FR_model("model/face_recognizer_light.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 40);

	bovar::FaceLandmarker FL(FL_model);
	bovar::FaceRecognizer FR(FR_model);
	// recognization threshold
	float threshold = 0.60;

	std::vector<std::pair<std::string, std::shared_ptr<float> > > reg_feat;      //注册信息
	
	std::vector<std::pair<std::string, std::shared_ptr<float> > > reg_result;    //输出结果

	//注册人脸
	//char picPath1[256] = { 0 };
	//cout << "Please Input Pic1 Path,with \\ ending: ";
	//cin >> picPath1;
	//printf("path1: %s\n", picPath1);

	vector<string> files1;
	getFiles("reg_files/"/*picPath1*/, files1, "*jpg");

	
	for (int i = 0; i < files1.size(); ++i)
	{
		string p1;
		p1.assign("reg_files/").append(files1[i]).c_str();

		std::shared_ptr<float> feats(new float[FR.GetExtractFeatureSize()]);
		auto result = extract_feature_image(FD, FL, FR, p1, feats.get());
		if (!result) continue;//no face

		std::string pure_name = files1[i].substr(0, files1[i].find_last_of('.'));
		reg_feat.emplace_back(std::pair<std::string, std::shared_ptr<float>>(pure_name, feats));
	}
	std::cout << "reg files size:" << reg_feat.size() << std::endl;

    std::ostringstream oss;
	
	auto img = cv::imread("lbh_reg.jpg");
    BovarImageData simg;
    simg.height = img.rows;
    simg.width = img.cols;
    simg.channels = img.channels();
    simg.data = img.data;

	// Detect all faces
	auto face_infos = FD.detect(simg);

	for (int i = 0; i < face_infos.size; ++i)
	{
		int64_t target_index = -1;
		float max_sim = 0;

		auto &face = face_infos.data[i];
		std::unique_ptr<float[]> feature(new float[FR.GetExtractFeatureSize()]);

		//计算人脸区域的亮度
		bovar::QualityAssessor qa;
		qa.add_rule(bovar::BRIGHTNESS);
		BovarPointF points[5];
		FL.mark(simg, face.pos, points);
		qa.feed(simg, face.pos , points, 5);
		auto result1 = qa.query(bovar::BRIGHTNESS);
		std::cout << "face brightness level: " << result1.level << ", score: " << result1.score << std::endl;
	
		extract_feature_imagedata(FL, FR, simg, face.pos, feature.get());

		for (size_t index = 0; index < reg_feat.size(); ++index)
		{
			auto & pair_name_feat = reg_feat[index];
			float current_sim = FR.CalculateSimilarity(feature.get(), pair_name_feat.second.get());
			reg_result.push_back(std::make_pair(pair_name_feat.first, std::make_shared<float>(current_sim)));
			
			if (current_sim > max_sim)
			{
				max_sim = current_sim;
				target_index = index;
			}
		}
		//比对分数降序排列, 打印top 10
		std::partial_sort(reg_result.begin(), reg_result.end(),
                      reg_result.end(),
                      [](const auto& lhs, const auto& rhs) {
                          return *lhs.second > *rhs.second;
                      });
					  
    	// 打印前10组输出
    	int count = 0;
    	for (const auto& item : reg_result) {
			std::cout << *item.second << ":  " << item.first << std::endl;
        	count++;
        	if (count == 10) {
            	break;
        	}
    	}
    	std::cout << std::endl;
	
		cv::rectangle(img, cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height), CV_RGB(255, 0, 0), 3);

		// similarity greater than threshold, means recognized
		if (max_sim > threshold)
		{
			oss.str("");
			oss << reg_feat[target_index].first;
			//cv::putText(frame, reg_feat[target_index].first, cv::Point(face.pos.x, face.pos.y - 5), CV_FONT_HERSHEY_COMPLEX, 1, CV_RGB(0, 0, 255));
			putTextZH(img, oss.str().c_str(), cv::Point(face.pos.x, face.pos.y - 5), Scalar(0,255,0), 40, "楷体");
			std::cout << "compare score: " << max_sim << std::endl;
		}
	}
	cv::imshow("Face Recognition", img);

	char c = cv::waitKey(30);
	if (c == 'q'/*cv::waitKey(30) >= 0*/)
	{
		std::cout << "IMAGE SHOW OVER!" << std::endl;
		return 0;
	}
	
	system("pause");

	return 0;
}


//人脸比对. 应用逻辑:默认不带口罩检测，正常识别，应用配置带口罩识别，则加上口罩检测以及阈值调整。应用配置在带口罩模式下,
//先检测是否带了口罩，不带按照正常0.60的阈值比对，带了按照0.48的阈值比对，模型还是同一个。暂不需要face_recognizer_mask.bin模型
/*
模型    | 特征长度 | 一般阈值 | 说明
face_recognizer.bin | 1024 | 0.62 | 通用场景高精度人脸识别
face_recognizer_mask.bin | 512 | 0.48 | 带口罩人脸识别模型
face_recognizer_light.bin | 512 |0.55| 轻量级人脸识别模型
*/
int video_face_recognize()
{
	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);
	bovar::ModelSetting FL_model("model/face_landmarker_pts5.bin", device, id);
	bovar::ModelSetting FR_model("model/face_recognizer.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 40);

	bovar::FaceLandmarker FL(FL_model);
	bovar::FaceRecognizer FR(FR_model);
	// recognization threshold
	float threshold = 0.60;

	std::vector<std::pair<std::string, std::shared_ptr<float> > > reg_feat;

	//注册人脸
	//char picPath1[256] = { 0 };
	//cout << "Please Input Pic1 Path,with \\ ending: ";
	//cin >> picPath1;
	//printf("path1: %s\n", picPath1);

	vector<string> files1;
	getFiles("reg_files/"/*picPath1*/, files1, "*jpg");

	
	for (int i = 0; i < files1.size(); ++i)
	{
		string p1;
		p1.assign("reg_files/").append(files1[i]).c_str();

		std::shared_ptr<float> feats(new float[FR.GetExtractFeatureSize()]);
		auto result = extract_feature_image(FD, FL, FR, p1, feats.get());
		if (!result) continue;//no face

		std::string pure_name = files1[i].substr(0, files1[i].find_last_of('.'));
		reg_feat.emplace_back(std::pair<std::string, std::shared_ptr<float>>(pure_name, feats));
	}
	std::cout << "reg files size:" << reg_feat.size() << std::endl;
	
    std::ostringstream oss;
	// Open default USB camera
	cv::VideoCapture capture;
	capture.open(0);

	cv::Mat frame;

	while (capture.isOpened())
	{
		capture >> frame;
		if (frame.empty()) continue;

		BovarImageData simg;
		simg.height = frame.rows;
		simg.width = frame.cols;
		simg.channels = frame.channels();
		simg.data = frame.data;

		// Detect all faces
		auto face_infos = FD.detect(simg);

		for (int i = 0; i < face_infos.size; ++i)
		{
			int64_t target_index = -1;
			float max_sim = 0;

			auto &face = face_infos.data[i];
			std::unique_ptr<float[]> feature(new float[FR.GetExtractFeatureSize()]);
			extract_feature_imagedata(FL, FR, simg, face.pos, feature.get());

			for (size_t index = 0; index < reg_feat.size(); ++index)
			{
				auto & pair_name_feat = reg_feat[index];
				float current_sim = FR.CalculateSimilarity(feature.get(), pair_name_feat.second.get());
				if (current_sim > max_sim)
				{
					max_sim = current_sim;
					target_index = index;
				}
			}

			cv::rectangle(frame, cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height), CV_RGB(255, 0, 0), 3);

			// similarity greater than threshold, means recognized
			if (max_sim > threshold)
			{
				oss.str("");
			    oss << reg_feat[target_index].first;
				//cv::putText(frame, reg_feat[target_index].first, cv::Point(face.pos.x, face.pos.y - 5), CV_FONT_HERSHEY_COMPLEX, 1, CV_RGB(0, 0, 255));
				putTextZH(frame, oss.str().c_str(), cv::Point(face.pos.x, face.pos.y - 5), Scalar(0,255,0), 40, "楷体");
				std::cout << "compare score: " << max_sim << std::endl;
			}
		}
		cv::imshow("Face Recognition", frame);

		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");

	return 0;
}

//人脸比对轻量模型
int video_face_light_recognize()
{
	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);
	bovar::ModelSetting FL_model("model/face_landmarker_pts5.bin", device, id);
	bovar::ModelSetting FR_model("model/face_recognizer_light.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 30);

	bovar::FaceLandmarker FL(FL_model);
	bovar::FaceRecognizer FR(FR_model);
	// recognization threshold with light model.
	float threshold = 0.48;

	std::vector<std::pair<std::string, std::shared_ptr<float> > > reg_feat;

	//注册人脸
	//char picPath1[256] = { 0 };
	//cout << "Please Input Pic1 Path,with \\ ending: ";
	//cin >> picPath1;
	//printf("path1: %s\n", picPath1);

	vector<string> files1;
	getFiles("reg_files/"/*picPath1*/, files1, "*jpg");

	
	for (int i = 0; i < files1.size(); ++i)
	{
		string p1;
		p1.assign("reg_files/").append(files1[i]).c_str();

		std::shared_ptr<float> feats(new float[FR.GetExtractFeatureSize()]);
		auto result = extract_feature_image(FD, FL, FR, p1, feats.get());
		if (!result) continue;//no face

		std::string pure_name = files1[i].substr(0, files1[i].find_last_of('.'));
		reg_feat.emplace_back(std::pair<std::string, std::shared_ptr<float>>(pure_name, feats));
	}
	std::cout << "reg files size:" << reg_feat.size() << std::endl;
	

	// Open default USB camera
	cv::VideoCapture capture;
	capture.open(0);
	std::ostringstream oss;

	cv::Mat frame;

	while (capture.isOpened())
	{
		capture >> frame;
		if (frame.empty()) continue;

		BovarImageData simg;
		simg.height = frame.rows;
		simg.width = frame.cols;
		simg.channels = frame.channels();
		simg.data = frame.data;

		// Detect all faces
		auto face_infos = FD.detect(simg);

		for (int i = 0; i < face_infos.size; ++i)
		{
			int64_t target_index = -1;
			float max_sim = 0;

			auto &face = face_infos.data[i];
			std::unique_ptr<float[]> feature(new float[FR.GetExtractFeatureSize()]);
			extract_feature_imagedata(FL, FR, simg, face.pos, feature.get());

			for (size_t index = 0; index < reg_feat.size(); ++index)
			{
				auto & pair_name_feat = reg_feat[index];
				float current_sim = FR.CalculateSimilarity(feature.get(), pair_name_feat.second.get());
				if (current_sim > max_sim)
				{
					max_sim = current_sim;
					target_index = index;
				}
			}

			cv::rectangle(frame, cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height), CV_RGB(255, 0, 0), 3);

			// similarity greater than threshold, means recognized
			if (max_sim > threshold)
			{
				oss.str("");
			    oss << reg_feat[target_index].first;
				//cv::putText(frame, reg_feat[target_index].first, cv::Point(face.pos.x, face.pos.y - 5), CV_FONT_HERSHEY_COMPLEX, 1, CV_RGB(0, 0, 255));
				putTextZH(frame, oss.str().c_str(), cv::Point(face.pos.x, face.pos.y - 5), Scalar(0,255,0), 40, "楷体");
			    //cv::putText(frame, reg_feat[target_index].first, cv::Point(face.pos.x, face.pos.y - 5), CV_FONT_HERSHEY_COMPLEX, 1, CV_RGB(0, 0, 255));
				std::cout << "compare score: " << max_sim << std::endl;
			}
			else
				std::cout << "compare score: " << max_sim << "    NO PASS" << std::endl;
		}
		cv::imshow("Face Recognition with light", frame);

		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");

	return 0;
}


//带口罩人脸比对
int video_face_mask_recognize()
{
	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);
	bovar::ModelSetting FL_model("model/face_landmarker_pts5.bin", device, id);
	bovar::ModelSetting FR_model("model/face_recognizer_mask.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 40);

	bovar::FaceLandmarker FL(FL_model);
	bovar::FaceRecognizer FR(FR_model);
	// recognization threshold with mask
	float threshold = 0.48;

	std::vector<std::pair<std::string, std::shared_ptr<float> > > reg_feat;

	//注册人脸
	//char picPath1[256] = { 0 };
	//cout << "Please Input Pic1 Path,with \\ ending: ";
	//cin >> picPath1;
	//printf("path1: %s\n", picPath1);

	vector<string> files1;
	getFiles("reg_files/"/*picPath1*/, files1, "*jpg");

	
	for (int i = 0; i < files1.size(); ++i)
	{
		string p1;
		p1.assign("reg_files/").append(files1[i]).c_str();

		std::shared_ptr<float> feats(new float[FR.GetExtractFeatureSize()]);
		auto result = extract_feature_image(FD, FL, FR, p1, feats.get());
		if (!result) continue;//no face

		std::string pure_name = files1[i].substr(0, files1[i].find_last_of('.'));
		reg_feat.emplace_back(std::pair<std::string, std::shared_ptr<float>>(pure_name, feats));
	}
	std::cout << "reg files size:" << reg_feat.size() << std::endl;
	

	// Open default USB camera
	cv::VideoCapture capture;
	capture.open(0);

	cv::Mat frame;
	std::ostringstream oss;

	while (capture.isOpened())
	{
		capture >> frame;
		if (frame.empty()) continue;

		BovarImageData simg;
		simg.height = frame.rows;
		simg.width = frame.cols;
		simg.channels = frame.channels();
		simg.data = frame.data;

		// Detect all faces
		auto face_infos = FD.detect(simg);

		for (int i = 0; i < face_infos.size; ++i)
		{
			int64_t target_index = -1;
			float max_sim = 0;

			auto &face = face_infos.data[i];
			std::unique_ptr<float[]> feature(new float[FR.GetExtractFeatureSize()]);
			extract_feature_imagedata(FL, FR, simg, face.pos, feature.get());

			for (size_t index = 0; index < reg_feat.size(); ++index)
			{
				auto & pair_name_feat = reg_feat[index];
				float current_sim = FR.CalculateSimilarity(feature.get(), pair_name_feat.second.get());
				if (current_sim > max_sim)
				{
					max_sim = current_sim;
					target_index = index;
				}
			}

			cv::rectangle(frame, cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height), CV_RGB(255, 0, 0), 3);

			// similarity greater than threshold, means recognized
			if (max_sim > threshold)
			{
				oss.str("");
			    oss << reg_feat[target_index].first;
				//cv::putText(frame, reg_feat[target_index].first, cv::Point(face.pos.x, face.pos.y - 5), CV_FONT_HERSHEY_COMPLEX, 1, CV_RGB(0, 0, 255));
				putTextZH(frame, oss.str().c_str(), cv::Point(face.pos.x, face.pos.y - 5), Scalar(0,255,0), 40, "楷体");
				std::cout << "compare score: " << max_sim << std::endl;
			}
		}
		cv::imshow("Face Recognition with Mask", frame);

		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}
	}
	system("pause");
	return 0;
}

int video_face_detect()
{
	static double start = 0;
	static double time = 0;

	//load face-detect model
	bovar::ModelSetting::Device device = bovar::ModelSetting::CPU;
	int id = 0;
	bovar::ModelSetting FD_model("model/face_detector.bin", device, id);

	bovar::FaceDetector FD(FD_model);
	FD.set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE, 20);

	cv::Mat img;
	VideoCapture cap(0);
	if (!cap.isOpened())
	{
		printf("Camera can't be opened!\n");
		return 0;
	}
	while (true)
	{
		cap >> img;
		if (img.empty())
		{
			continue;
		}

		BovarImageData simg;
		simg.height = img.rows;
		simg.width = img.cols;
		simg.channels = img.channels();
		simg.data = img.data;


		clock_t startTime, endTime;
		startTime = clock();//计时开始

		auto faces = FD.detect(simg);

		endTime = clock();//计时结束
		std::cout << "The run time is: " << (double)(endTime - startTime) / CLOCKS_PER_SEC << "s" << std::endl;

		std::cout << faces.size << std::endl;

		//Face Rect[121,154,253,318]
		for (int i = 0; i < faces.size; ++i) {
			auto &face = faces.data[i];
			auto &pos = face.pos;

			std::cout << "Face Rect: [" << pos.x << ", " << pos.y << ", " << pos.width << ", " << pos.height << "]" << std::endl;
			cv::rectangle(img, cv::Rect(pos.x, pos.y, pos.width, pos.height), CV_RGB(0, 128, 128), 3);
		}

		imshow("Face Detect", img);

		// 一旦捕捉到键盘输入信号，即发送程序终止信号给每个线程
		char c = cv::waitKey(30);
		if (c == 'q'/*cv::waitKey(30) >= 0*/)
		{
			std::cout << "IMAGE SHOW OVER!" << std::endl;
			return 0;
		}

	}
	system("pause");
	
	return 0;
}

int image_quality_estimator()
{
	bovar::ModelSetting fd_setting;
	fd_setting.set_device(BOVAR_DEVICE_CPU);
	fd_setting.append("model/face_detector.bin");
	bovar::FaceDetector FD(fd_setting);

	bovar::ModelSetting fl_setting;
	fl_setting.set_device(BOVAR_DEVICE_CPU);
	fl_setting.append("model/face_landmarker_pts5.bin");
	bovar::FaceLandmarker FL(fl_setting);

	vector<string> files1;
	getFiles("reg_files_1/"/*picPath1*/, files1, "*jpg");

	
	for (int i = 0; i < files1.size(); ++i)
	{
		string p1;
		p1.assign("reg_files_1/").append(files1[i]).c_str();

		cv::Mat img = cv::imread(p1);

		// 转换为灰度图像
    	cv::Mat grayImage;
    	cv::cvtColor(img, grayImage, cv::COLOR_BGR2GRAY);
	
		BovarImageData simg;
		simg.height = img.rows;
		simg.width = img.cols;
		simg.channels = img.channels();
		simg.data = img.data;

		std::cout << "pic_name: " << files1[i].c_str(); 
		auto faces = FD.detect(simg);

		if (faces.size <= 0)
		{
			std::cout << " no face." << std::endl;
			continue;
		}
	
		//找出最大人脸, 还可以调用检测函数detect_v2返回向量再排序
		int maxface_index = 0;
		int maxface_width = 0;
		if (faces.size > 1)
		{
			for (int i = 0; i < faces.size; i++)
			{
				if (maxface_width < faces.data[i].pos.width)
				{
					maxface_width = faces.data[i].pos.width;
					maxface_index = i;
				}
			}
		}
		// 定义区域
    	cv::Rect regionOfInterest(faces.data[maxface_index].pos.x, faces.data[maxface_index].pos.y, faces.data[maxface_index].pos.width, faces.data[maxface_index].pos.height);  
    	// 提取指定区域
   		cv::Mat roi = grayImage(regionOfInterest);
    	// 计算亮度平均值
    	double meanBrightness = cv::mean(roi)[0];
		std::cout << "  cv brightness : " << meanBrightness << std::endl;
	
		BovarPointF points[5];
		FL.mark(simg, faces.data[maxface_index].pos, points);

		//计算人脸区域的亮度,清晰度
		bovar::QualityAssessor qa;
		qa.add_rule(bovar::BRIGHTNESS);    //亮度
		qa.add_rule(bovar::CLARITY);       //清晰度
		qa.feed(simg, faces.data[maxface_index].pos , points, 5);
		auto result1 = qa.query(bovar::BRIGHTNESS);
		auto result2 = qa.query(bovar::CLARITY);
		//std::cout << "  brightness level: " << result1.level << " , score: " << result1.score;
		//std::cout << "  clarity level: " << result2.level << " , score: " << result2.score << std::endl;
		
	}
	std::cout << files1.size() << " pics done."<< std::endl;

		
	return 0;
}


int image_resize()
{
	cv::Mat srcImage = cv::imread("resize1600x1200.jpg");
	if (!srcImage.data)
		return -1;
	cv::imshow("原图", srcImage);

	//将图像缩小(利用参数dsize设定输出图像的大小)
	//Mat small_img;
	//resize(srcImage, small_img, Size(150, 100), 0, 0, INTER_AREA);
	//cv::imshow("small_img", small_img);

	//最近邻插值(利用参数fx和fy设定输出图像的缩放比例)
	//Mat big_img1;
	//double fx = 2, fy = 2;
	//resize(small_img, big_img1, Size(0, 0), fx, fy, INTER_AREA);
	//cv::imshow("big_img1", big_img1);

	//双线性插值(利用参数dsize设定输出图像的大小)
	Mat big_img2;
	resize(srcImage, big_img2, Size(1920, 1080), 0, 0, INTER_LINEAR);
	//保存图像
	cv::imwrite("resize_save.jpg", big_img2);
	cv::imshow("big_img2", big_img2);

	//双三次插值(利用参数fx和fy设定输出图像的缩放比例)
	//Mat big_img3;
	//resize(small_img, big_img3, Size(0, 0), fx, fy, INTER_CUBIC);
	//cv::imshow("big_img3", big_img3);

	cv::waitKey(0);
	return 0;
}



int main() {
	int number;
	printf("face demo test:\n\n");
	printf("1, image face detect.\n");
	printf("2, image face landmark.\n");
	printf("3, video face attribute.\n");    //人脸属性:年龄,性别,眼睛状态
	printf("4, video face mask detect.\n");
	printf("5, video face quality.\n");      //亮度，分辨率，清晰度，完整度，姿态估计.(包含detect,landmark5，landmark68,pose_estimation,quality_lbn模型)
	printf("6, video face detect.\n");
	printf("7, video face track.\n");
	printf("8, video face antispoof by video.\n");
	printf("9, image face compare(1:1).\n");
	printf("10, video face recognize.\n");
	printf("11, video face light recognize.\n");
	printf("12, video face mask recognize.\n");
	printf("13, image face antispoof.\n");
	printf("14, video face antispoof by frame.\n");
	printf("15, image face recognize(1:N).\n");
	printf("16, image quality estimator.\n");
	printf("17, image resize.\n\n");               //图片缩放

	printf("please input:");
	scanf("%d", &number);

	switch (number)
	{
	case 1:
		image_face_detect();
		break;
	case 2:
		image_face_landmark();
		break;
	case 3:
		video_face_attribute();
		break;
	case 4:
		video_face_mask_detect();
		break;
	case 5:
		video_face_quality();
		break;
	case 6:
		video_face_detect();
		break;
	case 7:
		video_face_track();
		break;
	case 8:
		video_face_antispoof();
		break;
	case 9:
		image_face_compare();
		break;
	case 10:
		video_face_recognize();
		break;
	case 11:
		video_face_light_recognize();
		break;
	case 12:
		video_face_mask_recognize();
		break;
	case 13:
		image_face_antispoof_byframe();
		break;
	case 14:
		video_face_antispoof_byframe();
		break;
	case 15:
		image_face_match();
		break;
	case 16:
		image_quality_estimator();
		break;
	case 17:
		image_resize();
		break;
	default:
		printf("error input.\n");
		break;
	}



	return 0;
	
}
