// Created by bovar on 2023/02/27.
#include <jni.h>
#include <string>
#include <android/asset_manager_jni.h>
#include <android/bitmap.h>
#include <android/log.h>
#include <opencv2/opencv.hpp>
#include <bovar/Common/Struct.h>
#include <bovar/FaceDetector.h>
#include <bovar/FaceTracker.h>
#include <bovar/FaceLandmarker.h>
#include <bovar/FaceAntiSpoofing.h>
#include <bovar/MaskDetector.h>
#include <bovar/FaceRecognizer.h>
#include "tools.h"
#include "bovarface.hpp"


using namespace bovar::BOVAR_FACE_DETECTOR_NAMESPACE_VERSION;

using namespace std;

#define ASSERT(status, ret)     if (!(status)) { return ret; }
#define ASSERT_FALSE(status)    ASSERT(status, false)

//活体检测缩放倍数
#define LIVE_SCALE  4

//人脸跟踪缩放倍数,配置成2,缩小为原1/4大小,人脸跟踪大概一米距离,配置为不缩小,满足两米距离.
#define TRACK_SCALE 1

//light模型特征值大小是512, big模型特征值大小是1024
#define FEATURE_SIZE  1024

/**说明: 该JNI只是演示DEMO,实际应用需要进行以下方面的优化.
 * 1, 接口的传参合法性判断.
 * 2, 接口的扩展。根据算法底层封装更丰富的外部接口
 * 3, 内存的管理。防止内存泄漏.
 * 4, 性能优化。包括数据格式的转化以及灵活适配算法.
 */
//globals, 多线程调用全局变量不使用
//如果图片分辨率太高，考虑缩放，人脸跟踪的模型初始化和分辨率有关，注意处理。
//static cv::Mat image;
//static cv::Mat cimage;
//static BovarImageData simage;
//static BovarRect sbox;
//static std::vector<BovarPointF> points5;
//static std::vector<BovarPointF> points68;
static Bovarface bovarNet;
//static int init=1;

/**Bitmap图片转为opencv图片格式
 *参数: [in] obj_bitmap - Android bitmap图片
 *     [out] matrix    - opencv格式cv::Mat图片
 *返回: bool - true表示转换成功
 *说明：opencv的使用是方便图片格式转换以及预处理.算法本身不依赖opencv库
 */
bool BitmapToMatrix(JNIEnv * env, jobject obj_bitmap, cv::Mat & matrix) {
    void * bitmapPixels;                                            // 保存图片像素数据
    AndroidBitmapInfo bitmapInfo;                                   // 保存图片参数

    ASSERT_FALSE( AndroidBitmap_getInfo(env, obj_bitmap, &bitmapInfo) >= 0);        // 获取图片参数
    ASSERT_FALSE( bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGBA_8888
                  || bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGB_565 );          // 只支持 ARGB_8888 和 RGB_565
    ASSERT_FALSE( AndroidBitmap_lockPixels(env, obj_bitmap, &bitmapPixels) >= 0 );  // 获取图片像素（锁定内存块）
    ASSERT_FALSE( bitmapPixels );

    if (bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGBA_8888) {
        cv::Mat tmp(bitmapInfo.height, bitmapInfo.width, CV_8UC4, bitmapPixels);    // 建立临时 mat
        tmp.copyTo(matrix);                                                         // 拷贝到目标 matrix
    } else {
        cv::Mat tmp(bitmapInfo.height, bitmapInfo.width, CV_8UC2, bitmapPixels);
        cv::cvtColor(tmp, matrix, cv::COLOR_BGR5652RGB);
    }
    AndroidBitmap_unlockPixels(env, obj_bitmap);            // 解锁
    return true;
}

/**opencv格式图片转换为Bitmap
 *参数: [in] matrix - opencv格式图片
 *     [out] obj_bitmap - Android Bitmap图片
 *返回: bool - true表示转换成功
 */
bool MatrixToBitmap(JNIEnv * env, cv::Mat & matrix, jobject obj_bitmap) {
    void * bitmapPixels;                                            // 保存图片像素数据
    AndroidBitmapInfo bitmapInfo;                                   // 保存图片参数

    ASSERT_FALSE( AndroidBitmap_getInfo(env, obj_bitmap, &bitmapInfo) >= 0);        // 获取图片参数
    ASSERT_FALSE( bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGBA_8888
                  || bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGB_565 );          // 只支持 ARGB_8888 和 RGB_565
    ASSERT_FALSE( matrix.dims == 2
                  && bitmapInfo.height == (uint32_t)matrix.rows
                  && bitmapInfo.width == (uint32_t)matrix.cols );                   // 必须是 2 维矩阵，长宽一致
    ASSERT_FALSE( matrix.type() == CV_8UC1 || matrix.type() == CV_8UC3 || matrix.type() == CV_8UC4 );
    ASSERT_FALSE( AndroidBitmap_lockPixels(env, obj_bitmap, &bitmapPixels) >= 0 );  // 获取图片像素（锁定内存块）
    ASSERT_FALSE( bitmapPixels );

    if (bitmapInfo.format == ANDROID_BITMAP_FORMAT_RGBA_8888) {
        cv::Mat tmp(bitmapInfo.height, bitmapInfo.width, CV_8UC4, bitmapPixels);
        switch (matrix.type()) {
            case CV_8UC1:   cv::cvtColor(matrix, tmp, cv::COLOR_GRAY2RGBA);     break;
            case CV_8UC3:   cv::cvtColor(matrix, tmp, cv::COLOR_RGB2RGBA);      break;
            case CV_8UC4:   matrix.copyTo(tmp);                                 break;
            default:        AndroidBitmap_unlockPixels(env, obj_bitmap);        return false;
        }
    } else {
        cv::Mat tmp(bitmapInfo.height, bitmapInfo.width, CV_8UC2, bitmapPixels);
        switch (matrix.type()) {
            case CV_8UC1:   cv::cvtColor(matrix, tmp, cv::COLOR_GRAY2BGR565);   break;
            case CV_8UC3:   cv::cvtColor(matrix, tmp, cv::COLOR_RGB2BGR565);    break;
            case CV_8UC4:   cv::cvtColor(matrix, tmp, cv::COLOR_RGBA2BGR565);   break;
            default:        AndroidBitmap_unlockPixels(env, obj_bitmap);        return false;
        }
    }
    AndroidBitmap_unlockPixels(env, obj_bitmap);                // 解锁
    return true;
}

/**opencv格式图片缩放，宽高等比例缩放
 *参数: [in]  matrix        - opencv格式图片
 *     [out] matrix_resize - 缩放后的opencv格式图
 *返回: bool - true表示缩放成功
 */
bool MatrixResize(JNIEnv * env, cv::Mat & matrix, cv::Mat & matrix_resize) {
    if(matrix.empty()) return false;

    int scale = 2;        //缩放倍数
    cv::resize(matrix, matrix_resize, Size(matrix.cols / scale, matrix.rows / scale), 0, 0,INTER_NEAREST);
    return true;
}

/**opencv格式转换,YUV格式转换为RGB888格式
 *参数: [in]  yuv           - YUV数据, opencv格式
 *     [out] rgb24         - RGB888数据, opencv格式
 *返回: bool - true表示转换成功
 *注意: YUV具体的格式需要指定到cvtColor第三个参数
 */
bool YUV2BGR(JNIEnv * env, char *yuv_data, int width, int height, cv::Mat & rgb24) {
    if(width != rgb24.cols || height != rgb24.rows) return false;
    cv::Mat yuv(height*3/2, width, CV_8UC1, (uchar *)yuv_data);
    cv::cvtColor(yuv,rgb24, COLOR_YUV2RGBA_NV21);
    return true;
}

extern "C" JNIEXPORT jboolean
Java_com_freeview_facerecognizedemo_BovarFace_YUV2BGR(JNIEnv * env, jobject thiz, jbyteArray yuv_data, int width, int height, jobject out_bitmap) {
    //if(width != rgb24.cols || height != rgb24.rows) return false;
    //jbyteArray转jbyte
    jbyte *yuvArray = env->GetByteArrayElements(yuv_data, NULL);

    cv::Mat yuv(height*3/2, width, CV_8UC1, (uchar *)yuvArray);
    cv::Mat src;
    cv::cvtColor(yuv,src, COLOR_YUV2RGBA_NV21);

    cv::Mat dst;
    transpose(src, dst);
    cv::Mat rgb24;
    flip(dst, rgb24, 1);

    MatrixToBitmap(env, rgb24, out_bitmap);

    //释放faceArray
    env->ReleaseByteArrayElements(yuv_data,yuvArray,0);

    return JNI_TRUE;
}

/**模型初始化
 *参数: [in]  cstapath     - 模型路径
 *     [in]  string_array - 模型名称字符串
 *     [in]  video_width  - 人脸跟踪视频宽
 *     [in]  video_height - 人脸跟踪视频高
 *返回: bool - true表示模型加载成功
 */
extern "C" JNIEXPORT jboolean
Java_com_freeview_facerecognizedemo_BovarFace_loadModel(JNIEnv *env,jobject thiz,jstring cstapath,jobjectArray string_array,jint video_width,jint video_height) {
    const char *modelpath = env->GetStringUTFChars(cstapath, 0); //jstring 转char*
    //LOGI("model path:%s",modelpath);
    //TO DO 授权验证
    /*string license_str = bovarNet.Init_license(modelpath);
    if(license_str != "ok")
    {
        if(license_str == "license file open fail.")
            LOGE("license:open license fail.");
        if(license_str == "license file verify fail.")
            LOGE("license:verify license fail.");
        return JNI_FALSE;
    }
    else
        LOGI("license ok.");*/
    bovarNet.Init_face_detect(modelpath);                  //加载人脸检测模型(默认加载)
    jint strlength = env->GetArrayLength(string_array);   //string_array 为要加载模型名称的字符串数组
    for (int i = 0; i < strlength; ++i) {
        jstring str = static_cast<jstring>(env->GetObjectArrayElement(string_array, i));
        const char* func = env->GetStringUTFChars(str,NULL);
        LOGI("加载模型:%s",func);
        string res = bovarNet.Init(modelpath,func,video_width,video_height);
        if(res !="ok"){
            LOGE("输入模型:%s名称不对",func);
            return JNI_FALSE;
        }
        else{
            LOGI("%s初始化成功",func);
        }
        env->ReleaseStringUTFChars(str,func);
    }

    env->ReleaseStringUTFChars(cstapath, modelpath);
    return JNI_TRUE;
}

/**设置检测最小人脸
 *参数: [in]  min_face     - 最小人脸尺寸
 *返回: void
 */
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_setMinFace(JNIEnv *env,jobject thiz,jdouble min_face){
    bovarNet.set_min_face_size(min_face);
    LOGI("最小人脸设置成功,min_face=%f",min_face);
}

/**设置跟踪最小人脸
 *参数: [in]  min_face     - 最小人脸尺寸
 *返回: void
 */
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_setTrackMinFace(JNIEnv *env,jobject thiz,jint track_min_face){
    bovarNet.set_track_min_face(track_min_face);
    LOGI("最小跟踪人脸设置成功,track_min_face=%f",track_min_face);
}

/**设置活体检测的阈值
 *参数: [in] - clarity 清晰度阈值,一般设置为0.3
 *     [in] - reality  活体检测阈值,一般设置为0.9
 *返回: void
 */
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_setLiveThreshold(JNIEnv *env,jobject thiz,jfloat clarity,jfloat reality){
    bovarNet.set_live_threshold(clarity,reality);
    LOGI("活体检测阈值设置成功,clarity=%f,reality=%f",clarity,reality);
}

/**设置视频活体检测的需要帧数
 *参数: [in] frames_number - 活体检测需要的帧数
 *返回: void
 */
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_setLiveVedioFrame(JNIEnv *env,jobject thiz,jint frames_number){
    bovarNet.set_live_video_frame(frames_number);
    LOGI("活体检测视频帧数设置成功,frames_number=%d",frames_number);
}

/**获取特征值大小
 *参数: void
 *返回值: 特征值大小.固定值512.
 */
extern "C" JNIEXPORT jint JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_getFeatureSize(JNIEnv *env,jobject thiz){
    return bovarNet.get_feature_size();
}

////视频活体检测重置,开启下次活体检测
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_resetVideoLive(JNIEnv *env,jobject thiz){
    return bovarNet.reset_video_live();
}

/**人脸检测
 *参数: [in] input - 输入的图像
 *返回:人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
 */
extern "C" JNIEXPORT jintArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectFace(JNIEnv *env, jobject thiz, jobject input) {
    cv::Mat image;
    cv::Mat cimage;
    bool bit_cv = BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;
    BovarFaceInfoArray faces = bovarNet.detect_face(simage);     //调用人脸检测
    if (faces.size==0){
        return nullptr;
    }
    if(faces.size>0) {
        auto face = faces.data[0];                  //取第1个人脸,这里需取最大人脸
        BovarRect sbox = face.pos;
        //float score = face.score;
        int x1 = int(sbox.x), y1 = int(sbox.y), width = int(sbox.width), height = int(sbox.height);
        int bbox[4] = {x1, y1, width, height};
        jintArray boxInfo = env->NewIntArray(4);
        env->SetIntArrayRegion(boxInfo, 0, 4, bbox);
        return boxInfo;
    }
}

/**人脸跟踪
 *参数: [in] input - 输入的图像
 *返回:人脸框信息int[5]:PID,人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
 */
extern "C" JNIEXPORT jintArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_trackFace(JNIEnv *env, jobject thiz, jobject input) {
    cv::Mat image;
    cv::Mat image_scale;
    cv::Mat cimage;
    bool bit_cv = BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,image_scale,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //图片由480*640缩放为240*320
    //cv::resize(image_scale, cimage, Size(image_scale.cols / TRACK_SCALE, image_scale.rows / TRACK_SCALE), 0, 0,INTER_NEAREST);
    //opencv图片转Bovar图片
    //BovarImageData simage;
    //simage.width = cimage.cols;
    //simage.height = cimage.rows;
    //simage.channels = cimage.channels();
    //simage.data = cimage.data;

    BovarImageData simage;
    simage.width = image_scale.cols;
    simage.height = image_scale.rows;
    simage.channels = image_scale.channels();
    simage.data = image_scale.data;

    BovarTrackingFaceInfoArray faces = bovarNet.track_face(simage);     //调用人脸跟踪
    if (faces.size==0){
        return nullptr;
    }
    if(faces.size>0) {
        auto face = faces.data[0];                  //取第1个人脸,这里需取最大人脸
        BovarRect sbox = face.pos;
        //float score = face.score;
        int pid = face.PID;
        int x1 = TRACK_SCALE * int(sbox.x), y1 = TRACK_SCALE * int(sbox.y), width = TRACK_SCALE * int(sbox.width), height = TRACK_SCALE * int(sbox.height);   //坐标变回480x640
        int bbox[5] = {pid,x1, y1, width, height};
        jintArray trackInfo = env->NewIntArray(5);
        env->SetIntArrayRegion(trackInfo, 0, 5, bbox);
        return trackInfo;
    }
}

/**5点特征点检测.
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: 5个点的横纵坐标double[5*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明: 5点特征点检测需加载的模型为landmark5
    */
extern "C" JNIEXPORT jdoubleArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_landmark5(JNIEnv *env, jobject thiz, jobject input,jintArray face_pos) {
    cv::Mat image;
    cv::Mat cimage;
    bool bit_cv = BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    std::vector<BovarPointF> points5 = bovarNet.detect_land5(simage, sbox);              //5点特征点检测

    //BovarPointF向量转double数组
    double land5[10];
    if (!points5.empty())
    {
        memcpy(land5, points5.data(), points5.size()*sizeof(BovarPointF));
    }

    //返回jdoubleArray
    jdoubleArray land5Info = env->NewDoubleArray(10);
    env->SetDoubleArrayRegion(land5Info, 0, 10, land5);
    return land5Info;
}

/**68点特征点检测.
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回:68个点的横纵坐标double[68*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明:68点特征点检测需加载的模型为landmark68
    */
extern "C" JNIEXPORT jdoubleArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_landmark68(JNIEnv *env, jobject thiz, jobject input,jintArray face_pos) {
    cv::Mat image;
    cv::Mat cimage;
    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    std::vector<BovarPointF> points68 = bovarNet.detect_land68(simage, sbox);              //68点特征点检测

    //BovarPointF转float数组
    double land68[68*2];
    if (!points68.empty())
    {
        memcpy(land68, points68.data(), points68.size()*sizeof(BovarPointF));
    }

    //返回jfloatArray
    jdoubleArray land68Info = env->NewDoubleArray(68*2);
    env->SetDoubleArrayRegion(land68Info, 0, 68*2, land68);
    return land68Info;
}

/**口罩检测
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: boolean  -  true表示戴口罩
    *说明: 口罩检测需先获得人脸检测框,口罩检测模型mask_detector
    */
extern "C" JNIEXPORT jboolean JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectMask(JNIEnv *env, jobject thiz,jobject input,jintArray face_pos) {
    cv::Mat image;
    cv::Mat cimage;
    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    bool isMask = bovarNet.detect_mask(simage,sbox);
    return (jboolean)isMask;
}

/**戴口罩检测特征点
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: 5个点的横纵坐标double[5*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明: 戴口罩5点特征点检测需加载的模型为masklandmark5(face_landmarker_mask_pts5)
    */
extern "C" JNIEXPORT jdoubleArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_maskLandmark5(JNIEnv *env, jobject thiz,jobject input,jintArray face_pos) {
    cv::Mat image;
    cv::Mat cimage;
    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    std::vector<BovarPointF> points5 = bovarNet.detect_mask_landmark5(simage, sbox);              //戴口罩5点特征点检测

    //BovarPointF向量转double数组
    double land5[10];
    if (!points5.empty())
    {
        memcpy(land5, points5.data(), points5.size()*sizeof(BovarPointF));
    }

    jdoubleArray land5Info = env->NewDoubleArray(4);
    env->SetDoubleArrayRegion(land5Info,0,4,land5);
    return land5Info;
}

/**画人脸框及特征点
    *参数: [in] input  - 输入的图像
    *     [in] drawOfpts5 - 是否画人脸框及5个特征点
    *     [in] drawOfpts68 - 是否画人脸框及68个特征点
    *     [in] face_pos  -  人脸框信息
    *     [in] landmark -  特征点坐标,double类型,5点或者68点
    *     [out] bitmapOut - 外部创建,输出带人脸框及特征点的图像
    */
extern "C" JNIEXPORT void JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectDraw(JNIEnv *env, jobject thiz,jobject input,jboolean drawOfpts5,jboolean drawOfpts68,jintArray face_pos,jdoubleArray landmark,jobject bitmapOut) {
    cv::Mat image;
    cv::Mat cimage;
    cv::Mat imageOut;
    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    cimage.copyTo(imageOut);                                  //TO DO,判断图像分辨率
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转float
    std::vector<BovarPointF> points5;
    std::vector<BovarPointF> points68;
    jdouble *landArray = env->GetDoubleArrayElements(landmark, NULL);
    if(drawOfpts5)
    {
        double land5[10];
        for(int i = 0; i < 10; i++)
        {
            land5[i] = landArray[i];
        }

        //float数组转BovarPointF向量
        BovarPointF land5Info;
        for(int i = 0; i < 5; i++)
        {
            land5Info.x = land5[2*i];
            land5Info.y = land5[2*i+1];
            points5.push_back(land5Info);
        }
    }
    if(drawOfpts68)
    {
        double land68[68*2];
        for(int i = 0; i < 68*2; i++)
        {
            land68[i] = landArray[i];
        }

        //float数组转BovarPointF向量
        BovarPointF land68Info;
        for(int i = 0; i < 68; i++)
        {
            land68Info.x = land68[2*i];
            land68Info.y = land68[2*i+1];
            points68.push_back(land68Info);
        }
    }

    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark,landArray,0);

    if(drawOfpts5){
        draw_box(imageOut, sbox);              //画人脸框
        draw_points(imageOut, points5);        //画5点特征点
    }
    if(drawOfpts68){
        draw_box(imageOut, sbox);              //画人脸框
        draw_points(imageOut, points68);        //画68点特征点
    }

    cv::cvtColor(imageOut,imageOut,COLOR_BGR2RGBA);
    MatrixToBitmap(env,imageOut,bitmapOut);
}

/**单帧活体检测
    *参数：[in]  input  - 输入的图像
    *     [in]  face_pos  - 人脸框信息
    *     [in]  landmark5 - 5点特征点,double类型
    *返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测(视频活体时)
    */
extern "C" JNIEXPORT jint JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_liveDetect(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {

    cv::Mat image;
    cv::Mat image_scale;
    cv::Mat cimage;
    cv::Mat imageOut;
    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,image_scale,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    //图片由480*640缩放为240*320
    cv::resize(image_scale, cimage, Size(image_scale.cols / LIVE_SCALE, image_scale.rows / LIVE_SCALE), 0, 0,INTER_NEAREST);
    cimage.copyTo(imageOut);                                  //TO DO,判断图像分辨率

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0]/LIVE_SCALE;
    sbox.y = faceArray[1]/LIVE_SCALE;
    sbox.width = faceArray[2]/LIVE_SCALE;
    sbox.height = faceArray[3]/LIVE_SCALE;
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转double
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    double land5[10];
    for(int i = 0; i < 10; i++)
    {
        land5[i] = land5Array[i]/LIVE_SCALE;
    }

    //double数组转BovarPointF向量
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5[2*i];
        land5Info.y = land5[2*i+1];
        points5.push_back(land5Info);
    }

    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    //单帧活体检测
    int status = bovarNet.detect_live(simage,sbox,points5);

    return status;
}

/**视频活体检测
    *参数：[in]  input  - 输入的图像
    *     [in]  face  - 人脸框信息
    *     [in]  landmark5 - 5点特征点,double类型
    *返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测
    *说明: 默认需要10帧,前9帧返回3(正在检测),第10帧返回真人判断.
    */
extern "C" JNIEXPORT jint JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_liveDetectVideo(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {
    cv::Mat image;
    cv::Mat cimage;
    cv::Mat imageOut;
    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式
    cimage.copyTo(imageOut);                                  //TO DO,判断图像分辨率
    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转float
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    double land5[10];
    for(int i = 0; i < 10; i++)
    {
        land5[i] = land5Array[i];
    }

    //double数组转BovarPointF向量
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5[2*i];
        land5Info.y = land5[2*i+1];
        points5.push_back(land5Info);
    }

    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    //视频活体检测
    int status = bovarNet.detect_live_video(simage,sbox,points5);
    return status;
}

/**裁剪人脸
     *参数 [in]  input  - 输入图像
     *    [in]  landmark5 - 特征点坐标
     *    [out] output - 裁剪后的人脸[外部创建Bitmap,图片大小由人脸框确定]
     *返回 boolean  -  true表示裁剪人脸成功.
    */
extern "C" JNIEXPORT jboolean JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_cropFace(JNIEnv *env,jobject thiz, jobject input, jdoubleArray landmark5,jobject bitmapOut){
    cv::Mat image;           //原始opencv格式图像
    cv::Mat cimage;          //格式转换后的opencv格式图像
    cv::Mat crop_image;      //外部创建的Bitmap
    cv::Mat imageOut;        //格式转换后的opencv格式图像

    BitmapToMatrix(env,input,image);  //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    BitmapToMatrix(env,bitmapOut,crop_image);                 //bitmap转cvMat,格式还为RGBA,外部创建的Bitmap，是否有问题？
    cv::cvtColor(crop_image,imageOut,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jdoubleArray转double
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    double land5[10];
    for(int i = 0; i < 10; i++)
    {
        land5[i] = land5Array[i];
    }

    //double数组转BovarPointF向量
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5[2*i];
        land5Info.y = land5[2*i+1];
        points5.push_back(land5Info);
    }

    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    BovarImageData crop_img;
    bool crop_flag = bovarNet.crop_face(simage,points5.data(),crop_img);
    if(crop_flag)
    {
        //图片的分辨率判断
        imageOut.data = crop_img.data;
        cv::cvtColor(imageOut,imageOut,COLOR_BGR2RGBA);
        MatrixToBitmap(env,imageOut,bitmapOut);
        return JNI_TRUE;
    }
    else
    {
        return JNI_FALSE;
    }

}

/**特征提取
     *参数 [in] input  - 输入图像
     *    [in] landmark5 - 5点特征点坐标
     *返回 float[]  -    特征码
     *注意:特征码float数组固定大小512.可通过getFeatureSize获取
    */
extern "C" JNIEXPORT jfloatArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_extractFeature(JNIEnv *env,jobject thiz, jobject input, jdoubleArray landmark5){
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;


    //jdoubleArray转double
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    double land5[10];
    for(int i = 0; i < 10; i++)
    {
        land5[i] = land5Array[i];
    }

    //float数组转BovarPointF向量
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5[2*i];
        land5Info.y = land5[2*i+1];
        points5.push_back(land5Info);
    }
    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    //特征提取
    float fea[FEATURE_SIZE];
    bovarNet.extract_feature(simage,points5.data(),fea);

    //返回特征码
    jfloatArray fea_array = env->NewFloatArray(FEATURE_SIZE);
    env->SetFloatArrayRegion(fea_array,0,FEATURE_SIZE,fea);
    return fea_array;

}

/**给定裁剪人脸,提取特征
     *参数 [in] input  - 裁剪后的人脸图像
     *返回 float[]  -    特征码
     *注意:特征码float数组固定大小512.可通过getFeatureSize获取
     */
extern "C" JNIEXPORT jfloatArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_extractFeatureByCropFace(JNIEnv *env,jobject thiz, jobject input){
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;


    //特征提取
    float fea[512];
    bovarNet.extract_feature_cropedface(simage,fea);

    //返回特征码
    jfloatArray fea_array = env->NewFloatArray(512);
    env->SetFloatArrayRegion(fea_array,0,512,fea);
    return fea_array;
}

/**特征比对
     *参数 [in] features1  - 特征码1
     *    [in] features2  - 特征码2
     *返回 float  -   比对分数
    */
extern "C" JNIEXPORT jfloat JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_compareFeature(JNIEnv *env,jobject thiz, jfloatArray feature1, jfloatArray feature2){
    //获取特征码1
    //jfloatArray转float
    jfloat *feaArray1 = env->GetFloatArrayElements(feature1, NULL);
    float fea1[FEATURE_SIZE];
    for(int i = 0; i < FEATURE_SIZE; i++)
    {
        fea1[i] = feaArray1[i];
    }
    //释放
    env->ReleaseFloatArrayElements(feature1,feaArray1,0);

    //获取特征码2
    //jfloatArray转float
    jfloat *feaArray2 = env->GetFloatArrayElements(feature2, NULL);
    float fea2[FEATURE_SIZE];
    for(int i = 0; i < FEATURE_SIZE; i++)
    {
        fea2[i] = feaArray2[i];
    }
    //释放
    env->ReleaseFloatArrayElements(feature2,feaArray2,0);

    //特征比对
    float score = bovarNet.compare_feature(fea1,fea2);
    return score;
}


//todo 人脸清晰度评估
extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_evaluateClarity(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转<BovarPointF> vector
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5Array[2*i];
        land5Info.y = land5Array[2*i+1];
        points5.push_back(land5Info);
    }
    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    char* clarity= bovarNet.evaluate_clarity(simage,sbox,points5);
    return env->NewStringUTF(clarity);
}

//todo 人脸明亮度评估
extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_evaluateBright(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转<BovarPointF> vector
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5Array[2*i];
        land5Info.y = land5Array[2*i+1];
        points5.push_back(land5Info);
    }
    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    char* bright= bovarNet.evaluate_bright(simage,sbox,points5);
    return env->NewStringUTF(bright);
}

//todo 人脸完整度评估
extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_evaluateIntergrity(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转<BovarPointF> vector
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5Array[2*i];
        land5Info.y = land5Array[2*i+1];
        points5.push_back(land5Info);
    }
    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    char* gender= bovarNet.evaluate_integrity(simage,sbox,points5);
    return env->NewStringUTF(gender);
}
//todo 人脸分辨率评估
extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_evaluateResolution(JNIEnv *env,jobject thiz, jobject input, jintArray face_pos,jdoubleArray landmark5) {
    cv::Mat image;
    cv::Mat cimage;

    BitmapToMatrix(env,input,image);                //bitmap转cvMat,格式还为RGBA
    cv::cvtColor(image,cimage,COLOR_RGBA2BGR);     //opencv RGBA格式转RGB格式

    //opencv图片转Bovar图片
    BovarImageData simage;
    simage.width = cimage.cols;
    simage.height = cimage.rows;
    simage.channels = cimage.channels();
    simage.data = cimage.data;

    //jintArray转BovarRect结构体
    jint *faceArray = env->GetIntArrayElements(face_pos, NULL);
    BovarRect sbox;
    sbox.x = faceArray[0];
    sbox.y = faceArray[1];
    sbox.width = faceArray[2];
    sbox.height = faceArray[3];
    //释放faceArray
    env->ReleaseIntArrayElements(face_pos,faceArray,0);

    //jdoubleArray转<BovarPointF> vector
    jdouble *land5Array = env->GetDoubleArrayElements(landmark5, NULL);
    BovarPointF land5Info;
    std::vector<BovarPointF> points5;
    for(int i = 0; i < 5; i++)
    {
        land5Info.x = land5Array[2*i];
        land5Info.y = land5Array[2*i+1];
        points5.push_back(land5Info);
    }
    //释放land5Array
    env->ReleaseDoubleArrayElements(landmark5,land5Array,0);

    char* resolution= bovarNet.evaluate_resolution(simage,sbox,points5);
    return env->NewStringUTF(resolution);
}

////以下功能不用
//todo 人脸姿态评估
/*extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_evaluatePose(JNIEnv *env, jobject thiz) {
    char* pose= bovarNet.evaluate_pose(simage,sbox,points5);
    return env->NewStringUTF(pose);
}*/
//todo 性别预测
/*extern "C" JNIEXPORT jstring JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectGender(JNIEnv *env, jobject thiz) {
    char* gender= bovarNet.predict_gender(simage,points5);
    return env->NewStringUTF(gender);
}*/
//todo 年龄预测
/*extern "C" JNIEXPORT jint JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectAge(JNIEnv *env, jobject thiz) {
    int age= bovarNet.predict_age(simage,points5);
    return (jint)age;
}*/
//todo 眼睛状态检测
/*
extern "C" JNIEXPORT jobjectArray JNICALL
Java_com_freeview_facerecognizedemo_BovarFace_detectEyeState(JNIEnv *env, jobject thiz) {
    vector<string> eyeState = bovarNet.detect_eyestate(simage,points5);
    const char* leftState = eyeState[0].c_str();
    const char* rightState = eyeState[1].data();
    const char* State[]={leftState,rightState};
    jstring str;
    jobjectArray args=0;
    jsize  len = eyeState.size();
    args =(env)->NewObjectArray(len,(env)->FindClass("java/lang/String"),0);
    for(int i=0;i<len;i++){
        str=(env)->NewStringUTF(State[i]);
        (env)->SetObjectArrayElement(args,i,str);
    }
    return args;

//    jintArray returnArray = env->NewIntArray(2);
//    env->SetIntArrayRegion(returnArray,0,2,eyeState);
//    return returnArray;

}*/