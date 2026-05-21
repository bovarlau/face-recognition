package com.freeview.facerecognizedemo.activity.presenter;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.ImageFormat;
import android.graphics.Rect;
import android.graphics.YuvImage;
import android.hardware.Camera;
import android.util.Log;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.activity.view.DetectFaceView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.util.ArrayList;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * @author lbh
 * @date 2023/04/25.
 * @description: 检测人脸Presenter
 */

public class DetectFacePresenter  extends BasePresenter implements Camera.PreviewCallback {

    private DetectFaceView detectFaceView;
    private Bitmap resultImg;
    private Bitmap output;
    private Bitmap input;
    private boolean isDetect = false;
    private boolean isOK = true;
    private byte[] theData;
    private Bitmap bitmap;
    private ScheduledExecutorService scheduledExecutorService;
    private ExecutorService executorService;

    public DetectFacePresenter(DetectFaceView detectFaceView) {
        this.detectFaceView = detectFaceView;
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
     * 从图片中检测人脸
     * 调用检测人脸接口，获得图片中的人脸数据
     *
     * @param bitmap
     */
    public void detectFaceByImg(Bitmap bitmap) {
        long startTime = System.currentTimeMillis(); //起始时间
        int []ret_box = DemoApplication.bovarFace.detectFace(bitmap);
        long endTime = System.currentTimeMillis();    //结束时间
        long runTime = endTime - startTime;
        Log.i("FaceRecognizeDemo", String.format("image face detect runtime %d ms", runTime));

        Rect facerect = new Rect();
        if (ret_box != null) {
            // 有人脸，取第一个最大人脸
            facerect.left = ret_box[0];
            facerect.top = ret_box[1];
            facerect.right = ret_box[0] + ret_box[2];
            facerect.bottom = ret_box[1] + ret_box[3];
            resultImg = BitmapUtils.cutBitmap(bitmap, facerect);
            detectFaceView.detectFaceByImgSuccess(resultImg);
        } else {
            // 没有人脸
            detectFaceView.detectFaceByImgFailed();
        }
    }

    /**
     * 从相机数据流中检测人脸
     * 调用检测人脸接口，获得相机数据流中的人脸数据
     *
     * @param data
     */
    public void detectFaceByByte(final byte[] data) {
        executorService.execute(new Runnable() {
            @Override public void run() {
                DemoApplication.bovarFace.YUV2BGR(data, DemoApplication.yuv_video_width, DemoApplication.yuv_video_height, bitmap);
                //face detect
                long startTime = System.currentTimeMillis(); //起始时间
                int []ret_box = DemoApplication.bovarFace.detectFace(bitmap);
                long endTime = System.currentTimeMillis();    //结束时间
                long runTime = endTime - startTime;
                Log.i("FaceRecognizeDemo", String.format("video face detect runtime %d ms", runTime));

                //resultImg = BitmapUtils.getCameraPreviewPicWithoutSave(data, DemoApplication.resultDegree);
                Rect facerect = new Rect();
                if (ret_box != null) {
                    // 有人脸，取第一个最大人脸
                    facerect.left = ret_box[0];
                    facerect.top = ret_box[1];
                    facerect.right = facerect.left + ret_box[2];
                    facerect.bottom = ret_box[1] + ret_box[3];
                    //画人脸框
                    detectFaceView.drawFaceBoxByByte(facerect);

                    //打印人脸框信息
                    //String facebox = String.valueOf("("+ret_box[0])+", "+String.valueOf(ret_box[1])+")"+", W:"+
                    //        String.valueOf(ret_box[2])+", H:"+String.valueOf(ret_box[3]);
                    //Log.i("FaceRecognizeDemo", "人脸框坐标:"+facebox);
                    //resultImg = BitmapUtils.cutBitmap(resultImg, facerect);
                    detectFaceView.detectFaceByByteSuccess(facerect);
                    isDetect = false;
                } else {
                    // 没有人脸
                    detectFaceView.detectFaceByByteFailed();
                    isDetect = false;
                }
            }
        });
    }

    //NV21数据转换为Bitmap
    private static Bitmap nv21ToBitmap(byte[] nv21, int width, int height) {
        Bitmap bitmap = null;
        try {
            YuvImage image = new YuvImage(nv21, ImageFormat.NV21, width, height, null);
            ByteArrayOutputStream stream = new ByteArrayOutputStream();
            image.compressToJpeg(new Rect(0, 0, width, height), 80, stream);
            bitmap = BitmapFactory.decodeByteArray(stream.toByteArray(), 0, stream.size());
            stream.close();
        } catch (IOException e) {
            e.printStackTrace();
        }
        return bitmap;
    }

    /**
     * 释放资源
     */
    public void release() {
        if (resultImg != null) {
            resultImg.recycle();
            resultImg = null;
        }
        if (output != null) {
            output.recycle();
            output = null;
        }
        if (input != null) {
            input.recycle();
            input = null;
        }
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
            detectFaceByByte(theData);
        }
    }
}
