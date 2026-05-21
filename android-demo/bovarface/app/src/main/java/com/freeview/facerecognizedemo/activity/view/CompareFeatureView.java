package com.freeview.facerecognizedemo.activity.view;

import android.graphics.Rect;

/**
 * @author lbh
 * @date 2023/04/27.
 * @description: 特征值对比（识别）View
 */

public interface CompareFeatureView {

    /**
     * 特征值对比成功
     *
     * @param score
     */
    void compareFeatureSuccess(String name, float score);

    /**
     * 特征值对比失败/出错
     */
    void compareFeatureFail();

    /**
     * 检测活体失败
     */
    void detectLiveFailed();

    /**
     * 从相机数据流中检测到人脸后画框
     * @param faceRect
     */
    void drawFaceBoxByRecognize(Rect faceRect);
}
