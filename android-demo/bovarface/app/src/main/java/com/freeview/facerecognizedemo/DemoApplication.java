package com.freeview.facerecognizedemo;

import android.app.Application;
import android.content.Context;


/**
 * @author lbh
 * @date 2023/04/25.
 * @description: application
 */

public class DemoApplication extends Application {
    public static Context context;
    /**
     * 默认相机预览角度
     */
    public static final int DEFAULT_DISPLAY_DEGREE = 270;
    /**
     * 默认识别角度
     */
    public static final int DEFAULT_RECOGNIZE_DEGREE = 90;
    /**
     * 相机ID
     */
    public static int cameraId = 0;
    /**
     * 识别角度
     */
    public static int recognizeDegree = DEFAULT_RECOGNIZE_DEGREE;
    /**
     * 结果角度
     */
    public static int resultDegree = DEFAULT_DISPLAY_DEGREE;

    /**
     * 算法引擎初始化标志
     */
    public static boolean init_flag = false;

    /**
     * YUV预览帧分辨率为640x480,且需要右旋90度
     */
    public static int yuv_video_width  = 640;   //yuv预览帧宽
    public static int yuv_video_height = 480;   //yuv预览帧高

    /**
     * 比对默认阈值0.48
     */
    public static float threshold = 0.60f;

    /**
     * 算法类全局变量
     */
    public static BovarFace bovarFace=new BovarFace();

    @Override
    public void onCreate() {
        super.onCreate();
        context = this;
    }

    /**
     * 获取AppContext
     *
     * @return
     */
    public static Context getAppContext() {
        return context;
    }

}
