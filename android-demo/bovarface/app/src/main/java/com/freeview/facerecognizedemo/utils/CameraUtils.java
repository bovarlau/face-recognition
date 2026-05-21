package com.freeview.facerecognizedemo.utils;

import android.app.Activity;
import android.hardware.Camera;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.util.Log;

import java.io.IOException;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description: 相机工具类
 */

public class CameraUtils {
    /**
     * TAG
     */
    private static final String TAG = "CameraUtils";
    /**
     * 相机预览宽度
     */
    public static final int CAMERA_PREVIEW_WIDTH = 640;
    /**
     * 相机预览高度
     */
    public static final int CAMERA_PREVIEW_HEIGHT = 480;
    /**
     * 相机
     */
    private static Camera camera;

    /**
     * 打开相机
     *
     * @param holder
     */
    public static void openCamera(SurfaceHolder holder) throws IOException {
        openCamera(0, holder, CAMERA_PREVIEW_WIDTH, CAMERA_PREVIEW_HEIGHT);
    }

    /**
     * 打开相机
     *
     * @param holder
     * @param width
     * @param height
     * @throws IOException
     */
    public static void openCamera(SurfaceHolder holder, int width, int height)
            throws IOException {
        openCamera(0, holder, width, height);
    }

    /**
     * 打开相机
     *
     * @param cameraId
     * @param holder
     * @throws IOException
     */
    public static void openCamera(int cameraId, SurfaceHolder holder)
            throws IOException {
        openCamera(cameraId, holder, CAMERA_PREVIEW_WIDTH, CAMERA_PREVIEW_HEIGHT);
    }

    /**
     * 打开相机
     *
     * @param cameraId
     * @param holder
     * @param width
     * @param height
     * @throws IOException
     */
    public static void openCamera(int cameraId, SurfaceHolder holder, int width, int height)
            throws IOException {
        closeCamera();
        if (camera != null) {
            return;
        }
        int numberOfCameras = Camera.getNumberOfCameras();
        if (numberOfCameras == 0) {
            return;
        }
        camera = Camera.open(cameraId);
        camera.setPreviewDisplay(holder);
        Camera.Parameters parameters = camera.getParameters();
        parameters.setPreviewSize(width, height);
        camera.setParameters(parameters);
    }

    /**
     * 关闭相机
     */
    public static void closeCamera() {
        if (camera != null) {
            camera.release();
            camera = null;
        }
    }

    /**
     * 开始预览
     */
    public static void startPreview(Camera.PreviewCallback previewCallback) {
        if (camera != null) {
            camera.startPreview();
            camera.setPreviewCallback(previewCallback);
        }
    }

    /**
     * 停止预览
     */
    public static void stopPreview() {
        if (camera != null) {
            camera.stopPreview();
            camera.setPreviewCallback(null);
        }
    }

    /**
     * 获取摄像头数量
     *
     * @return
     */
    public static int getCameraNum() {
        return Camera.getNumberOfCameras();
    }

    /**
     * 设置摄像头角度
     *
     * @param activity
     * @param cameraId
     */
    public static int setCameraOrientation(Activity activity, int cameraId) {
        Camera.CameraInfo info = new Camera.CameraInfo();
        Camera.getCameraInfo(cameraId, info);
        int rotation = activity.getWindowManager().getDefaultDisplay().getRotation();
        int degrees = 0;
        switch (rotation) {
            case Surface.ROTATION_0:
                degrees = 0;
                break;
            case Surface.ROTATION_90:
                degrees = 90;
                break;
            case Surface.ROTATION_180:
                degrees = 180;
                break;
            case Surface.ROTATION_270:
                degrees = 270;
                break;
        }
        int result;
        Log.e(TAG, "[CAMERA]__orientation__" + info.orientation);
        if (info.facing == Camera.CameraInfo.CAMERA_FACING_FRONT) {
            // 前置
            result = (info.orientation + degrees) % 360;
            result = (360 - result) % 360;
            Log.e(TAG, "[CAMERA]__前__" + result);
        } else {
            // 后置
            result = (info.orientation - degrees + 360) % 360;
            Log.e(TAG, "[CAMERA]__后__" + result);
        }
        camera.setDisplayOrientation(result);
        return info.orientation;
    }
}
