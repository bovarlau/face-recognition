package com.freeview.facerecognizedemo;

import android.graphics.Bitmap;

public class BovarFace {
    static{
        System.loadLibrary("bovarface");

    }
    /**初始化,加载模型.如果加载人脸跟踪模型,需指定视频的分辨率.
    *参数: [in] datapath  - 模型文件目录
    *     [in] functions - 需要加载的模型字符串, 人脸检测模型是默认加载.其它模型如下:
    *                       "track","landmark5","landmark68","live","clarity","masklandmark5","mask","recognizer","bright","resolution","integrity"
    *     [in] video_width - 人脸跟踪视频宽
    *     [in] video_height - 人脸跟踪视频高
    *返回: boolean  -  true表示加载模型成功
    */
    public native boolean loadModel(String datapath,String[] functions,int video_width,int video_height);

    //参数设置
    /**设置检测的最小人脸
    *参数: [in] - min_face  默认最小人脸是20,一般设置为40
    */
    public native void setMinFace(double min_face);

    /**设置跟踪的最小人脸
     *参数: [in] - track_min_face  默认跟踪最小人脸是20,一般设置为40
     */
    public native void setTrackMinFace(int track_min_face);

    /**设置活体检测的阈值
    *参数: [in] - clarity 清晰度阈值,一般设置为0.3
    *     [in] - reality  活体检测阈值,一般设置为0.9
    */
    public native void setLiveThreshold(float clarity,float reality);

    /**设置视频活体检测的需要帧数
    *参数: [in] frames_number - 活体检测需要的帧数
    */
    public native void setLiveVedioFrame(int frames_number);


    /**视频活体检测重置,开启下次活体检测
     */
    public native void resetVideoLive();

    /**获取特征值大小
    *参数: void
    *返回值: 特征值大小.固定值512.
    */
    public native int  getFeatureSize();

    /**人脸检测
    *参数: [in] input - 输入的图像
    *返回:人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    */
    public native int[] detectFace(Bitmap input);

    /**人脸跟踪
    *参数: [in] input - 输入的图像
    *返回:跟踪ID以及人脸框信息int[5]: 跟踪pid,人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    */
    public native int[] trackFace(Bitmap input);

    /**5点特征点检测.
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: 5个点的横纵坐标double[5*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明: 5点特征点检测需加载的模型为landmark5
    */
    public native double[] landmark5(Bitmap input,int[] face_pos);

    /**68点特征点检测.
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回:68个点的横纵坐标double[68*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明:68点特征点检测需加载的模型为landmark68
    */
    public native double[] landmark68(Bitmap input,int[] face_pos);

    /**口罩检测
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: boolean  -  true表示戴口罩
    *说明: 口罩检测需先获得人脸检测框(人脸检测),口罩检测模型mask_detector
    */
    public native boolean detectMask(Bitmap input,int[] face_pos);


    /**戴口罩检测特征点
    *参数: [in] input - 输入的图像
    *      [in] face_pos - 人脸框信息int[4]:人脸框左上角坐标(x,y),人脸框宽width,人脸框高height
    *返回: 5个点的横纵坐标double[5*2].排列方式是point0横坐标,point0纵坐标,point1横坐标,point1纵坐标....
    *说明: 戴口罩5点特征点检测需加载的模型为masklandmark5(face_landmarker_mask_pts5)
    */
    public native double[] maskLandmark5(Bitmap input,int[] face_pos);

    /**画人脸框及特征点
    *参数: [in] input  - 输入的图像
    *     [in] drawOfpts5 - 是否画人脸框及5个特征点
     *    [in] drawOfpts68 - 是否画人脸框及68个特征点
    *     [in] face_pos  -  人脸框信息
     *    [in] landmark - 人脸特征点,5个特征点或者68个特征点
    *     [out] output - 输出带人脸框及特征点的图像
    */
    public native void detectDraw(Bitmap input,boolean drawOfpts5,boolean drawOfpts68,int[] face_pos,double[] landmark,Bitmap output);  //人脸框及5点特征点绘制

    /**单帧活体检测
    *参数：[in]  input     - 输入的图像
    *     [in]  face_pos  - 人脸框信息
    *     [in]  landmark5 - 5点特征点
    *返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测(视频活体时)
    */
    public native int liveDetect(Bitmap input, int[] face_pos, double[] landmark5);

    /**视频活体检测
    *参数：[in]  input     - 输入的图像
    *     [in]  face_pos  - 人脸框信息
    *     [in]  landmark5 - 5点特征点
    *返回: 0 - 真人, 1 - 假体, 2 - 无法判断, 3 - 正在检测
    *说明: 默认需要10帧,前9帧返回3(正在检测),第10帧返回真人判断.
    */
    public native int liveDetectVideo(Bitmap input, int[] face_pos, double[] landmark5);

    /**裁剪人脸
     *参数 [in]  input     - 输入图像
     *    [in]  landmark5 - 5点特征点坐标
     *    [out] output - 裁剪后的人脸[外部创建Bitmap]
     *返回 boolean  -  true表示裁剪人脸成功
    */
    public native boolean cropFace(Bitmap input, double[] landmark5, Bitmap output);

    /**特征提取
     *参数 [in] input  - 输入图像
     *    [in] landmark5 - 5点特征点坐标
     *返回 float[]  -    特征码
     *注意:特征码float数组固定大小512.可通过getFeatureSize获取
    */
    public native float[] extractFeature(Bitmap input, double[] landmark5);


    /**给定裁剪人脸,提取特征
     *参数 [in] input  -   裁剪后的人脸图像
     *返回 float[]  -      特征码
     *注意:特征码float数组固定大小512.可通过getFeatureSize获取
     */
    public native float[] extractFeatureByCropFace(Bitmap input);

    /**特征比对
     *参数 [in] features1  - 特征码1
     *    [in] features2  - 特征码2
     *返回 float  -   比对分数
    */
    public native float compareFeature(float[] features1, float[] features2);

    /**人脸清晰度评估
     *参数：[in]  input     - 输入的图像
     *     [in]  face_pos  - 人脸框信息
     *     [in]  landmark5 - 5点特征点
     *返回: "LOW", "MEDIUM", "HIGH"
     */
    public native String evaluateClarity(Bitmap input, int[] face_pos, double[] landmark5);

    /**人脸明亮度评估
     *参数：[in]  input     - 输入的图像
     *     [in]  face_pos  - 人脸框信息
     *     [in]  landmark5 - 5点特征点
     *返回: "LOW", "MEDIUM", "HIGH"
     */
    public native String evaluateBright(Bitmap input, int[] face_pos, double[] landmark5);

    /**人脸完整度评估
     *参数：[in]  input     - 输入的图像
     *     [in]  face_pos  - 人脸框信息
     *     [in]  landmark5 - 5点特征点
     *返回: "LOW", "MEDIUM", "HIGH"
     */
    public native String evaluateIntergrity(Bitmap input, int[] face_pos, double[] landmark5);

    /**人脸分辨率评估
     *参数：[in]  input     - 输入的图像
     *     [in]  face_pos  - 人脸框信息
     *     [in]  landmark5 - 5点特征点
     *返回: "LOW", "MEDIUM", "HIGH"
     */
    public native String evaluateResolution(Bitmap input, int[] face_pos, double[] landmark5);

    /**YUV格式转BITMAP,并右旋90度
     *参数: [in] yuv_data - 输入的YUV图像数据, NV21格式
     *     [in] yuv_width - 输入的YUV图像宽
     *     [in] yuv_height - 输入的YUV图像高
     *     [out] output  - 输出Bitmap图像
     *     返回值:TRUE
     */
    public native boolean YUV2BGR(byte[] yuv_data, int yuv_width,int yuv_height,Bitmap output);

}
