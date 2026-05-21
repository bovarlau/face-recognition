package com.freeview.facerecognizedemo.activity;

import android.graphics.Bitmap;
import android.net.Uri;
import android.support.v7.widget.SwitchCompat;
import android.view.View;
import android.widget.*;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.GetFaceFeaturePresenter;
import com.freeview.facerecognizedemo.activity.view.GetFaceFeatureView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;
import com.freeview.facerecognizedemo.utils.FeatureUtils;
import com.linchaolong.android.imagepicker.ImagePicker;

import java.util.ArrayList;

/**
 * @author lbh
 * @date 2023/04/27.
 * @description 从图片中提取特征值
 */

public class GetFaceFeatureByImgActivity extends BaseActivity
        implements GetFaceFeatureView, View.OnClickListener {

    private SwitchCompat multiSwitch;
    private ImageView demoFaceIv;
    private Button detectFaceBtn;
    private Bitmap demoImg;
    private TextView resultTv;
    private GetFaceFeaturePresenter getFaceFeaturePresenter = new GetFaceFeaturePresenter(this);

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_get_face_feature_by_img;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.get_feature_by_img;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        demoFaceIv = findViewById(R.id.demo_face_iv);
        detectFaceBtn = findViewById(R.id.detect_btn);
        detectFaceBtn.setOnClickListener(this);
        demoImg = BitmapUtils.getImageFromAssetsFile(this, "register.jpg");
        demoFaceIv.setImageBitmap(demoImg);
        resultTv = findViewById(R.id.result_tv);
        demoFaceIv.setOnClickListener(this);
        multiSwitch = findViewById(R.id.multi_switch);
        multiSwitch.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
            @Override public void onCheckedChanged(CompoundButton buttonView, boolean isChecked) {
                getFaceFeaturePresenter.setMulti(isChecked);
            }
        });
        multiSwitch.setChecked(false);

        getFaceFeaturePresenter.loadFeatures(getFaceFeaturePresenter.regFea,"/sdcard/bovarface/reg_fea/");
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.detect_btn) {
            getFaceFeaturePresenter.getFaceFeatureByImg(demoImg);
        } else if (id == R.id.demo_face_iv) {
            imagePicker.startChooser(this, new ImagePicker.Callback() {
                @Override public void onPickImage(Uri imageUri) {
                }

                @Override public void onCropImage(Uri imageUri) {
                    if (imageUri != null) {
                        demoImg = BitmapUtils.getBitmapFromUri(GetFaceFeatureByImgActivity.this, imageUri);
                        if (demoImg != null) {
                            demoFaceIv.setImageBitmap(demoImg);
                        } else {
                            Toast.makeText(GetFaceFeatureByImgActivity.this, R.string.select_img_null,
                                    Toast.LENGTH_SHORT).show();
                        }
                    } else {
                        Toast.makeText(GetFaceFeatureByImgActivity.this, R.string.select_img_null,
                                Toast.LENGTH_SHORT).show();
                    }
                }
            });
        }
    }

    /**
     * 提取特征值成功（单人脸）
     *
     * @param feature
     */
    @Override public void getFaceFeatureByImgSuccess(float[] feature) {
        resultTv.setText(String.format(getString(R.string.get_feature_length), FeatureUtils.encode(feature)));
    }

    /**
     * 提取特征值成功（多人脸）
     *
     * @param features
     */
    @Override public void getFaceFeaturesByImgSuccess(ArrayList<float[]> features) {
        resultTv.setText(String.format(getString(R.string.get_feature_length), features.size() + ""));
    }

    /**
     * 提取特征值失败
     */
    @Override public void getFaceFeatureByImgFailed() {
        resultTv.setText(R.string.detect_face_no_face);
    }

    @Override public void getFaceFeatureByByteSuccess(float[] feature) {
    }

    @Override public void getFaceFeaturesByByteSuccess(ArrayList<float[]> features) {

    }

    @Override public void getFaceFeatureByByteFailed() {
    }

    /**
     * 页面销毁
     */
    @Override protected void onDestroy() {
        super.onDestroy();
        if (demoImg != null) {
            demoImg.recycle();
            demoImg = null;
        }
    }
}