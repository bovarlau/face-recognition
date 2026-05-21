package com.freeview.facerecognizedemo.activity.presenter;

import android.graphics.Bitmap;
import android.hardware.Camera;
import android.util.Log;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.activity.view.DetectLiveView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 检测活体Presenter
 */

public class DetectLivePresenter extends BasePresenter implements Camera.PreviewCallback {
    private DetectLiveView detectLiveView;

    private boolean isDetect = false;
    private boolean isOK = true;
    private byte[] theData;
    private Bitmap bitmap;
    private ScheduledExecutorService scheduledExecutorService;
    private ExecutorService executorService;
    private  static int count = 0;

    public DetectLivePresenter(DetectLiveView detectLiveView) {
        this.detectLiveView = detectLiveView;
        //yuv原始视频帧为640*480,需要转为480*640且右旋90度的Bitmap.
        bitmap = Bitmap.createBitmap(DemoApplication.yuv_video_height, DemoApplication.yuv_video_width,
                Bitmap.Config.ARGB_8888);
        scheduledExecutorService = Executors.newSingleThreadScheduledExecutor();
        // 控制每2秒识别一次
        scheduledExecutorService.scheduleAtFixedRate(new Runnable() {
            @Override public void run() {
                isOK = true;
            }
        }, 0, DEFAULT_PERIOD_TIME, TimeUnit.MILLISECONDS);
        executorService = Executors.newSingleThreadExecutor();
    }

    /**
     * 从图片中检测活体
     * 调用检测活体接口，获得图片中的人脸是否活体
     *
     * @param bitmap
     */
    public void detectLiveByImg(Bitmap bitmap) {

        try {
            int live_flag = -1;
            //活体检测需先检测人脸以及landmark5
            int[] face_box = DemoApplication.bovarFace.detectFace(bitmap);
            double[] landmark5=DemoApplication.bovarFace.landmark5(bitmap,face_box); //5点特征点检测
            //单帧活体检测时间
            long startTime = System.currentTimeMillis(); //起始时间
            live_flag = DemoApplication.bovarFace.liveDetect(bitmap,face_box,landmark5);
            long endTime = System.currentTimeMillis();    //结束时间
            long runTime = endTime - startTime;
            Log.i("FaceRecognizeDemo", String.format("Image live detect runtime %d ms", runTime));
            Log.i("FaceRecognizeDemo", String.format("Image live detect result %d ", live_flag));
            detectLiveView.detectLiveByImgSuccess(live_flag);
        } catch (Exception ex) {
            detectLiveView.detectLiveByImgFailed();
        }
    }

    /**
     * 从相机数据流中检测人脸
     * 调用检测活体接口，获得相机数据流中的人脸是否活体
     *
     * @param data
     */
    public void detectLiveByByte(final byte[] data) {
        executorService.execute(new Runnable() {
            @Override public void run() {

                try {
                    DemoApplication.bovarFace.YUV2BGR(data, DemoApplication.yuv_video_width, DemoApplication.yuv_video_height, bitmap);
                    //测试,视频流里抓一帧,保存为jpg图片
                    /*try{
                        if(count == 2)
                        {
                            File file = new File("/sdcard/bovarface/capture.jpg");
                            FileOutputStream out = new FileOutputStream(file);
                            bitmap.compress(Bitmap.CompressFormat.JPEG,100,out);
                            out.flush();
                            out.close();

                            Log.i("FaceRecognizeDemo","capture frame done");
                        }
                    }catch(Exception e){
                        e.printStackTrace();
                    }
                    count++;*/

                    int []face_box = DemoApplication.bovarFace.detectFace(bitmap);
                    int live_flag = -1;
                    if (face_box != null)
                    {
                        double[] landmark5=DemoApplication.bovarFace.landmark5(bitmap,face_box); //5点特征点检测
                        //单帧活体检测时间
                        long startTime = System.currentTimeMillis(); //起始时间
                        live_flag = DemoApplication.bovarFace.liveDetect(bitmap,face_box,landmark5);
                        long endTime = System.currentTimeMillis();    //结束时间
                        long runTime = endTime - startTime;
                        Log.i("FaceRecognizeDemo", String.format("video live detect runtime %d ms", runTime));
                        Log.i("FaceRecognizeDemo", String.format("video live detect result %d ", live_flag));
                        detectLiveView.detectLiveByByteSuccess(live_flag);
                    }
                    else
                        detectLiveView.detectLiveByByteFailed();
                    isDetect = false;

                } catch (Exception ex) {
                    detectLiveView.detectLiveByByteFailed();
                } finally {
                    isDetect = false;
                }
            }
        });
    }

    /**
     * 相机数据回调
     *
     * @param data
     * @param camera
     */
    @Override public void onPreviewFrame(byte[] data, Camera camera) {
        if (!isDetect && isOK) {
            isDetect = true;
            isOK = false;
            theData = data;
            detectLiveByByte(theData);
        }
    }
}
