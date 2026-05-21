package com.freeview.facerecognizedemo.activity.view;

import android.graphics.Bitmap;
import android.graphics.Rect;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 检测人脸View
 */

public interface DetectFaceView {
    /**
     * 从图片中检测人脸成功
     *
     * @param face
     */
    void detectFaceByImgSuccess(Bitmap face);

    /**
     * 从图片中检测人脸失败
     */
    void detectFaceByImgFailed();

    /**
     * 从相机数据流中检测人脸成功
     *
     * @param faceRect
     */
    void detectFaceByByteSuccess(Rect faceRect);

    /**
     * 从相机数据流中检测人脸失败
     */
    void detectFaceByByteFailed();

    /**
     * 从图片中检测到人脸后画框
     * @param faceRect
     */
    void drawFaceBoxByImg(Rect faceRect);

    /**
     * 从相机数据流中检测到人脸后画框
     * @param faceRect
     */
    void drawFaceBoxByByte(Rect faceRect);
}
