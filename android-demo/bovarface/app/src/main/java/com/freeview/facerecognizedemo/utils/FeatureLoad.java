package com.freeview.facerecognizedemo.utils;

import java.util.Arrays;

public class FeatureLoad{
    public int picID;
    public String picName;
    public float[] picFeature;

    @Override
    public String toString() {
        return "FeatureLoad{" +
                "picID=" + picID +
                ", picName='" + picName + '\'' +
                ", picFeature=" + Arrays.toString(picFeature) +
                '}';
    }
}
