package com.freeview.facerecognizedemo.utils;

import java.nio.ByteBuffer;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description: 特征值工具类
 */

public class FeatureUtils {
    /**
     * float[] 特征转换string
     *
     * @param feature
     * @return
     */
    public static String encode(float[] feature) {
        if (feature == null) {
            return null;
        }
        ByteBuffer buffer = ByteBuffer.allocate(feature.length * 4);
        for (float f : feature) {
            buffer.putFloat(f);
        }
        return Base64.getEncoder().encodeToString(buffer.array());
    }
}
