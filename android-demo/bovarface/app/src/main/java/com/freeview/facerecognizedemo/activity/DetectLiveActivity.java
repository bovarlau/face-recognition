package com.freeview.facerecognizedemo.activity;

import android.view.View;
import android.widget.Button;
import com.freeview.facerecognizedemo.R;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description 检测活体
 */

public class DetectLiveActivity extends BaseActivity implements View.OnClickListener {

    private Button detectLiveByImgBtn;
    private Button detectLiveByByteBtn;

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_detect_live;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.detect_live;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        detectLiveByImgBtn = findViewById(R.id.detect_live_by_img_btn);
        detectLiveByImgBtn.setOnClickListener(this);
        detectLiveByByteBtn = findViewById(R.id.detect_live_by_byte_btn);
        detectLiveByByteBtn.setOnClickListener(this);
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.detect_live_by_img_btn) {
            turn(DetectLiveByImgActivity.class);
        } else if (id == R.id.detect_live_by_byte_btn) {
            turn(DetectLiveByByteActivity.class);
        }
    }
}