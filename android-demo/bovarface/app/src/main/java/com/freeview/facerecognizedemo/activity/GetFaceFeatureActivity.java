package com.freeview.facerecognizedemo.activity;

import android.view.View;
import android.widget.Button;
import com.freeview.facerecognizedemo.R;

/**
 * @author lbh
 * @date 2023/04/27.
 * @description 提取特征值
 */

public class GetFaceFeatureActivity extends BaseActivity implements View.OnClickListener {

    private Button getFaceFeatureByImgBtn;
    private Button getFaceFeatureByByteBtn;

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_get_face_feature;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.get_feature;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        getFaceFeatureByImgBtn = findViewById(R.id.get_feature_by_img_btn);
        getFaceFeatureByImgBtn.setOnClickListener(this);
        getFaceFeatureByByteBtn = findViewById(R.id.get_feature_by_byte_btn);
        getFaceFeatureByByteBtn.setOnClickListener(this);
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.get_feature_by_img_btn) {
            turn(GetFaceFeatureByImgActivity.class);
        } else if (id == R.id.get_feature_by_byte_btn) {
            turn(GetFaceFeatureByByteActivity.class);
        }
    }
}