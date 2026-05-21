package com.freeview.facerecognizedemo.activity;

import android.view.View;
import android.widget.Button;
import com.freeview.facerecognizedemo.R;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description 校验人脸
 */

public class DetectFaceActivity extends BaseActivity implements View.OnClickListener {

    private Button detectFaceByImgBtn;
    private Button detectFaceByByteBtn;

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_detect_fac;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.detect_face;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        detectFaceByImgBtn = findViewById(R.id.detect_face_by_img_btn);
        detectFaceByImgBtn.setOnClickListener(this);
        detectFaceByByteBtn = findViewById(R.id.detect_face_by_byte_btn);
        detectFaceByByteBtn.setOnClickListener(this);
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.detect_face_by_img_btn) {
            turn(DetectFaceByImgActivity.class);
        } else if (id == R.id.detect_face_by_byte_btn) {
            turn(DetectFaceByByteActivity.class);
        }
    }
}