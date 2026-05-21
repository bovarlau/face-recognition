package com.freeview.facerecognizedemo.activity.view;

import java.util.ArrayList;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description: 提取特征值View
 */

public interface GetFaceFeatureView {
    /**
     * 从图片中提取特征值成功（单人脸）
     *
     * @param feature
     */
    void getFaceFeatureByImgSuccess(float[] feature);

    /**
     * 从图片中提取特征值成功（多人脸）
     *
     * @param features
     */
    void getFaceFeaturesByImgSuccess(ArrayList<float[]> features);

    /**
     * 从图片中提取特征值失败
     */
    void getFaceFeatureByImgFailed();

    /**
     * 从相机数据流中提取特征值成功（单人脸）
     *
     * @param feature
     */
    void getFaceFeatureByByteSuccess(float[] feature);

    /**
     * 从相机数据流中提取特征值成功（多人脸）
     *
     * @param features
     */
    void getFaceFeaturesByByteSuccess(ArrayList<float[]> features);

    /**
     * 从相机数据流中提取特征值失败
     */
    void getFaceFeatureByByteFailed();
}
