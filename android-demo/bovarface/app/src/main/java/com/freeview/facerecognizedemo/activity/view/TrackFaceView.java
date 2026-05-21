package com.freeview.facerecognizedemo.activity.view;

import android.graphics.Bitmap;
import android.graphics.Rect;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 追踪人脸View
 */

public interface TrackFaceView {
    /**
     * 追踪人脸人脸成功
     *
     * @param faceId
     */
    void trackFaceSuccess(String faceId);

    /**
     * 追踪人脸失败
     */
    void trackFaceFailed();

    /**
     * 从相机数据流中检测到人脸后画框
     * @param faceRect
     */
    void drawFaceBoxByByte(Rect faceRect);
}
