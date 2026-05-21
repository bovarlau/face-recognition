package com.freeview.facerecognizedemo.activity.presenter;

import android.graphics.Bitmap;
import android.graphics.Rect;
import android.hardware.Camera;
import android.util.Log;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.activity.view.TrackFaceView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;

import java.util.ArrayList;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 追踪人脸Presenter
 */

public class TrackFacePresenter extends BasePresenter implements Camera.PreviewCallback {
    private TrackFaceView trackFaceView;
    private Bitmap resultImg;
    private Bitmap output;
    private Bitmap input;
    private boolean isTrack = false;
    private boolean isOK = true;
    private byte[] theData;
    private ScheduledExecutorService scheduledExecutorService;
    private ExecutorService executorService;

    private Bitmap bitmap;
    private int[] track_box;

    public TrackFacePresenter(TrackFaceView trackFaceView) {
        this.trackFaceView = trackFaceView;
        //初始化Bitmap, 480x640, YUV转Bitmap使用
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
     * 从相机数据流中追踪人脸
     * 调用追踪人脸接口，获得相机数据流中的人脸追踪
     *
     * @param data
     */
    public void trackFace(final byte[] data) {
        executorService.execute(new Runnable() {
            @Override public void run() {

                //YUV to BGR and rotate 90 degree
                long time1 = System.currentTimeMillis();
                DemoApplication.bovarFace.YUV2BGR(data, DemoApplication.yuv_video_width, DemoApplication.yuv_video_height, bitmap);
                long time2 = System.currentTimeMillis();
                Log.i("FaceRecognizeDemo", "YUV2BGR 耗时: "+(time2-time1));

                //face track
                long startTime = System.currentTimeMillis(); //起始时间
                track_box = DemoApplication.bovarFace.trackFace(bitmap);
                long endTime = System.currentTimeMillis();    //结束时间
                long runTime = endTime - startTime;
                Log.i("FaceRecognizeDemo", String.format("face track runtime %d ms", runTime));

                //resultImg = BitmapUtils.getCameraPreviewPicWithoutSave(data, DemoApplication.resultDegree);
                if (track_box != null && track_box.length > 1) {
                    // 有人脸，取第一个最大人脸
                    Rect facerect = new Rect();
                    facerect.left = track_box[1];
                    facerect.top = track_box[2];
                    facerect.right = track_box[1] + track_box[3];
                    facerect.bottom = track_box[2] + track_box[4];
                    //画人脸框
                    trackFaceView.drawFaceBoxByByte(facerect);

                    //resultImg = BitmapUtils.cutBitmap(resultImg, facerect);
                    String faceId = " " + track_box[0];
                    trackFaceView.trackFaceSuccess(faceId);
                    isTrack = false;
                } else {
                    // 没有人脸
                    trackFaceView.trackFaceFailed();
                    isTrack = false;
                }
            }
        });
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
        if (!isTrack && isOK) {
            isTrack = true;
            isOK = false;
            theData = data;
            trackFace(theData);
        }
    }
}
