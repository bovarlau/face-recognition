// Created by bovar on 2023/02/27.
#include <iostream>
#include <string>
#include <vector>
#include <android/asset_manager_jni.h>
#include <bovar/Common/CStruct.h>
#include <bovar/Common/Struct.h>
#include <bovar/FaceDetector.h>         //人脸检测
#include <bovar/FaceTracker.h>          //人脸跟踪
#include <bovar/FaceLandmarker.h>       //特征点检测
#include <bovar/FaceAntiSpoofing.h>     //活体检测
#include <bovar/MaskDetector.h>         //口罩检测
#include <bovar/FaceRecognizer.h>       //特征提取
#include <bovar/AgePredictor.h>         //年龄检测
#include <bovar/GenderPredictor.h>      //性别检测
#include <bovar/QualityStructure.h>     //遮挡评估
#include <bovar/QualityOfBrightness.h>  //亮度评估
#include <bovar/QualityOfResolution.h>  //分辨率评估
#include <bovar/QualityOfIntegrity.h>   //完整性评估
#include <bovar/QualityOfClarity.h>     //清晰度检测(传统)
#include <bovar/QualityOfPose.h>		//姿态评估(传统)
//#include <bovar/QualityOfLBN.h>       //清晰度评估(深度)
//#include <bovar/QualityOfPoseEx.h>    //姿态评估(深度)


using namespace std;
#define LOG_TAG "BovarFace"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,LOG_TAG,__VA_ARGS__)  // 定义LOGI类型
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR,LOG_TAG,__VA_ARGS__) // 定义LOGE类型

////各功能模型加载
////人脸检测器
bovar::FaceDetector *load_facedetect(string path) {
    bovar::ModelSetting setting;
    setting.append(path+"/face_detector.bin");
    return new bovar::FaceDetector(setting);
}

////人脸跟踪器,视频跟踪需要指定视频分辨率,同人脸检测模型
bovar::FaceTracker *load_facetrack(string path,int video_width,int video_height){
    bovar::ModelSetting setting;
    setting.append(path+"/face_detector.bin");
    return new bovar::FaceTracker(setting,video_width, video_height);
}

////5点特征点检测器
bovar::FaceLandmarker *load_landmark5(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/face_landmarker_pts5.bin");
    return new bovar::FaceLandmarker(setting);
}

////68点特征点检测器
bovar::FaceLandmarker *load_landmark68(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/face_landmarker_pts68.bin");
    return new bovar::FaceLandmarker(setting);
}

////活体检测
bovar::FaceAntiSpoofing *load_antispoof(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/fas_first.bin");
    setting.append(path+"/fas_second.bin");
    return new bovar::FaceAntiSpoofing(setting);
}

////戴口罩5点特征点检测
bovar::FaceLandmarker *load_mask_landmark5(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/face_landmarker_mask_pts5.bin");
    return new bovar::FaceLandmarker(setting);
}
////性别检测
/*bovar::GenderPredictor* load_gender_predictor(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/gender_predictor.bin");
    return new bovar::GenderPredictor(setting);
};*/
////年龄检测
/*
bovar::AgePredictor* load_age_predictor(string path) {
    bovar::ModelSetting setting;
    setting.append(path+"/age_predictor.bin");
    return new bovar::AgePredictor(setting);
}*/

////口罩检测
bovar::MaskDetector* load_mask_detect(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/mask_detector.bin");
    return new bovar::MaskDetector(setting);
}
////特征提取/比对
bovar::FaceRecognizer* load_recognizer(string path){
    bovar::ModelSetting setting;
    setting.append(path+"/face_recognizer_light.bin");
    return new bovar::FaceRecognizer(setting);
}


class Bovarface
{
public:
    Bovarface(){

    }
    ~Bovarface(){
        ////销毁new的空间
        delete faceDetector;
        delete faceTracker;
        delete landDetector5;
        delete landDetector68;
        delete liveDetector;
        delete maskDetector;
        delete maskLandmark5;
        delete faceRecognizer;
        delete qualityClarity;
        delete qualityBright;
        delete qualityIntegrity;
        delete qualityResolution;
    }

    //TO DO 授权
    //string Init_license(string path){
    //TO DO
    //}

    // 模型加载
    void Init_face_detect(string path){
        faceDetector = load_facedetect(path);                               ////人脸检测
    }
    void Init_face_track(string path,int video_width,int video_height){
        faceTracker = load_facetrack(path,video_width,video_height);        ////人脸跟踪
    }
    void Init_landmark5(string path){
        landDetector5 = load_landmark5(path);                               ////5点特征点检测
    }
    void Init_landmark68(string path){
        landDetector68 = load_landmark68(path);                             ////68点特征点检测
    }
    void Init_live(string path){
        liveDetector = load_antispoof(path);                                ////活体检测
    }
    void Init_mask_detect(string path){
        maskDetector = load_mask_detect(path);                              ////口罩检测
    }
    void Init_mask_landmark5(string path){
        maskLandmark5 = load_mask_landmark5(path);                          ////戴口罩5点特征点检测
    }
    void Init_face_recognizer(string path){
        faceRecognizer = load_recognizer(path);                             ////人脸比对
    }

    void Init_clarity(){
        qualityClarity = new bovar::QualityOfClarity();                     ////清晰度评估(传统)
    }
    void Init_bright(){
        qualityBright = new bovar::QualityOfBrightness();                   ////明亮度评估(传统)
    }
    void Init_resolution(){
        qualityResolution = new bovar::QualityOfResolution();               ////分辨率评估(传统)
    }

    void Init_integrity(){
        qualityIntegrity = new bovar::QualityOfIntegrity();                 ////人脸完整性评估
    }
    /*
    void Init_pose(){
        qualityPose = new bovar::QualityOfPose();                ////姿态评估(传统)
    }*/
    /*
    void Init_age(string path){
        agePredictor = new_ageP(path);                          ////年龄检测
    }*/
    /*void Init_gender(string path){
        genderPredictor = load_gender_predictor(path);          ////性别检测
    }*/
    /*void Init_eyeState(string path){
        eyeStateDetector = new_eyeD(path);                      ////眼睛状态检测
    }*/

    ////初始化模型加载,通过外部指定模块的字符串组合加载相应模型
    ////完整人脸识别必须加载的模块: track(facedetect), landmark5, live, recognizer
    string Init(string path, string func,int video_width,int video_height){
        if(func == "track"){
            Init_face_track(path,video_width,video_height);                  ////人脸跟踪
            return "ok";
        }
        if(func == "landmark5"){
            Init_landmark5(path);                  ////5点特征点检测
            return "ok";
        }
        if(func == "landmark68"){
            Init_landmark68(path);                  ////68点特征点检测
            return "ok";
        }
        else if(func == "live") {
            Init_live(path);                        ////活体检测
            return "ok";
        }
        else if(func == "maskLandmark5") {
            Init_mask_landmark5(path);              ////戴口罩5点特征点检测,需先加载检测戴口罩
            return "ok";
        }
        /*else if(func == "age") {
            Init_age(path);                         ////年龄预测
            return "ok";
        }
        else if(func == "gender") {
            Init_gender(path);                       ////性别预测
            return "init gender predictor ok";
        }*/
        else if(func == "maskDetect") {
            Init_mask_detect(path);                  ////检测戴口罩
            return "ok";
        }
        else if(func == "recognizer") {
            Init_face_recognizer(path);              ////人脸识别(包含特征提取和特征比对)
            return "ok";
        }
        /*else if(func == "eyeState") {
            Init_eyeState(path);                     ////眼睛状态检测
            return "init eye status ok";
        }*/
        else if(func =="clarity") {
            Init_clarity();                           ////图片质量清晰度检测
            return "ok";
        }
        else if(func == "bright"){
            Init_bright();                            ////图片质量亮度检测
            return "ok";
        }
        else if(func == "resolution"){
            Init_resolution();                        ////图片质量分辨率检测
            return "ok";
        }
        else if(func == "integrity"){
            Init_integrity();                         ////图片完整性检测
            return "ok";
        }
        else
            return func;

    }

    ////参数设置。人脸检测阈值默认不设置，人脸比对阈值默认不设置
    ////设置检测最小人脸尺寸,默认20，一般设置40
    void set_min_face_size(double min_face){
        faceDetector->set(bovar::FaceDetector::PROPERTY_MIN_FACE_SIZE,min_face);
    }

    void set_track_min_face(int face_min_size)
    {
        faceTracker->SetMinFaceSize(face_min_size);
    }

    ////活体清晰度跟活体阈值设置. 默认阈值为 clarity 0.3, threshold 0.8
    void set_live_threshold(float clarity,float threshold){
        liveDetector->SetThreshold(clarity,threshold);
    }

    ////视频活体检测视频帧数设置,默认10帧
    void set_live_video_frame(int frames_number){
        liveDetector->SetVideoFrameCount(frames_number);
    }

    ////视频活体检测重置,开启下次活体检测
    void reset_video_live(void){
        liveDetector->ResetVideo();
    }

    ////获取特征值大小
    int get_feature_size(void){
        return faceRecognizer->GetExtractFeatureSize();
    }

    ////接口函数
    /**人脸识别整体调用流程:
     * 1, 人脸跟踪(人脸检测).获得PID以及人脸框
     * 2, 跟踪到人脸,获得人脸框,5点特征点检测,再判断活体检测.
     * 3, 活体判定真人,裁剪人脸,特征提取,特征比对.
     */
    ////人脸检测
    BovarFaceInfoArray detect_face(const BovarImageData &simage){
        auto faces = faceDetector->detect(simage);
        return faces;
    }

    ////人脸跟踪
    BovarTrackingFaceInfoArray track_face(const BovarImageData &simage){
        auto faces = faceTracker->Track(simage);
        return faces;
    }

    ////5特征点检测(特征点坐标浮点表示)
    std::vector<BovarPointF> detect_land5(const BovarImageData &simage,const BovarRect &box){
        std::vector<BovarPointF> points = landDetector5->mark(simage, box);
        return points;
    }

    ////68特征点检测
    std::vector<BovarPointF> detect_land68(const BovarImageData &simage,const BovarRect &box){
        std::vector<BovarPointF> points = landDetector68->mark(simage, box);
        return points;
    }

    ////活体检测(输入单帧图像), 返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测
    int detect_live(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF> &points5){
        auto status = liveDetector->Predict(simage, box, points5.data());
        //print live score
        float clarity;
        float reality;
        liveDetector->GetPreFrameScore(&clarity, &reality);
        LOGI("live Status = %d, Clarity = %f, Reality = %f ",status,clarity,reality);
        return status;
    }

    ////视频帧活体检测
    ////默认需要10帧判断，前9帧返回正在检测状态，第10帧返回真假判断. 返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测
    int detect_live_video(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF> &points5){
        auto status = liveDetector->PredictVideo(simage, box, points5.data());
        return status;
    }

    ////口罩检测
    bool detect_mask(const BovarImageData &simage,const BovarRect &box){
        float score = 0;
        bool mask = maskDetector->detect(simage, box, &score);
        return mask;
    }

    ////口罩5点特征点检测
    ////mark_v2函数返回PointWithMask,结果包含5点特征点以及是否戴口罩的标志位
    std::vector<BovarPointF> detect_mask_landmark5(const BovarImageData& simage,const BovarRect& box){
        std::vector<BovarPointF> mask_land5;
        auto point_masks = maskLandmark5->mark_v2(simage, box);
        for(int i = 0; i < point_masks.size(); i++)
        {
            BovarPointF land5Info = point_masks[i].point;
            mask_land5.push_back(land5Info);
        }
        return mask_land5;
    }

    ////裁剪人脸
    bool crop_face(const BovarImageData &simage, const BovarPointF *points, BovarImageData &face){
        return faceRecognizer->CropFaceV2(simage,points,face);
    }

    ////特征提取
    void extract_feature(BovarImageData &simage, const BovarPointF *points, float *features){
        faceRecognizer->Extract(simage, points, features);
    }

    ////裁剪的人脸提取特征
    void extract_feature_cropedface(BovarImageData &simage, float *features){
        faceRecognizer->ExtractCroppedFace(simage,features);
    }

    ////特征值比对.该值与初始的阈值比对
    float compare_feature(const float *features1, const float *features2){
        float sim = faceRecognizer->CalculateSimilarity(features1,features2);
        return sim;
    }

    ////清晰度评估(传统)
    char* evaluate_clarity(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF>&points5){
        vector<char*> level_string = { "LOW", "MEDIUM", "HIGH" };
        bovar::QualityResult result = qualityClarity->check(simage, box, points5.data(), int(points5.size()));
        char* level=level_string[result.level];
        return level;
    }

    ////亮度评估(传统)
    char* evaluate_bright(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF>&points5){
        vector<char*> level_string = { "LOW", "MEDIUM", "HIGH" };
        bovar::QualityResult result = qualityBright->check(simage, box, points5.data(), int(points5.size()));
        char* level=level_string[result.level];
        return level;
    }

    ////完整性评估
    char* evaluate_integrity(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF>&points5){
        vector<char*> level_string = { "LOW", "MEDIUM", "HIGH" };
        bovar::QualityResult result = qualityIntegrity->check(simage, box, points5.data(), int(points5.size()));
        char* level=level_string[result.level];
        return level;
    }

    ////分辨率评估
    char* evaluate_resolution(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF>&points5){
        vector<char*> level_string = { "LOW", "MEDIUM", "HIGH" };
        bovar::QualityResult result = qualityResolution->check(simage, box, points5.data(), int(points5.size()));
        char* level=level_string[result.level];
        return level;
    }

    ////姿态评估
    /*char* evaluate_pose(const BovarImageData &simage,const BovarRect &box,const std::vector<BovarPointF>&points5){
        vector<char*> level_string = { "LOW", "MEDIUM", "HIGH" };
        bovar::QualityResult result = qualityPose->check(simage, box, points5.data(), int(points5.size()));
        char* level=level_string[result.level];
        return level;
    }*/

    ////年龄预测
    /*int predict_age(const BovarImageData& simage,const std::vector<BovarPointF>& points5){
        int age = 0;
        agePredictor->PredictAgeWithCrop(simage, points5.data(), age);
        return age;
    }*/

    ////性别预测
    /*char* predict_gender(const BovarImageData& simage,const std::vector<BovarPointF>& points5){
        bovar::GenderPredictor::GENDER gender;
        char* genderOut="male";
        genderPredictor->PredictGenderWithCrop(simage, points5.data(), gender);
        if(gender == bovar::GenderPredictor::FEMALE)
            genderOut="female";
        //  gender == bovar::GenderPredictor::FEMALE ? "female" : "male";
        return genderOut;
    }*/

    ////眼睛状态检测

private:
    bovar::FaceDetector *faceDetector;              ////人脸检测
    bovar::FaceTracker *faceTracker;                ////人脸跟踪
    bovar::FaceLandmarker *landDetector5;           ////特征点5点检测
    bovar::FaceLandmarker *landDetector68;          ////特征点68点检测
    bovar::FaceAntiSpoofing *liveDetector;          ////活体检测
    bovar::MaskDetector* maskDetector;              ////口罩检测
    bovar::FaceLandmarker *maskLandmark5;           ////戴口罩特征点5点检测
    bovar::FaceRecognizer *faceRecognizer;          ////特征提取&特征比对
    bovar::QualityRule* qualityClarity;             ////清晰度评估(传统)
    bovar::QualityRule* qualityBright;              ////亮度评估(传统)
    bovar::QualityOfIntegrity* qualityIntegrity;    ////完整性评估
    bovar::QualityRule* qualityResolution;          ////分辨率评估
    //bovar::QualityOfPose* qualityPose;              ////姿态评估(传统)
    //bovar::AgePredictor *agePredictor;              ////年龄预测
    //bovar::GenderPredictor*genderPredictor;         ////性别评估

};