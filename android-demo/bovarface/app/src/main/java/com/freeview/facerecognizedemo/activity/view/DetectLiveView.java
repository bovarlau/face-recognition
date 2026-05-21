package com.freeview.facerecognizedemo.activity.view;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 检测活体分数View
 */

public interface DetectLiveView {
    /**
     * 从图片中检测活体分数成功
     *
     * @param liveflag
     */
    void detectLiveByImgSuccess(int liveflag);

    /**
     * 从图片中检测活体分数失败
     */
    void detectLiveByImgFailed();

    /**
     * 从相机数据流中检测活体分数成功
     *
     * @param liveflag
     */
    void detectLiveByByteSuccess(int liveflag);

    /**
     * 从相机数据流中检测活体分数失败
     */
    void detectLiveByByteFailed();
}
