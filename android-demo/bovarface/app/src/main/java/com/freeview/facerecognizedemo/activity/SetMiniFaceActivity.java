package com.freeview.facerecognizedemo.activity;

import android.view.View;
import android.widget.Button;
import android.widget.NumberPicker;
import android.widget.Toast;
import com.freeview.facerecognizedemo.R;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description 设置最小人脸, Discard
 */

public class SetMiniFaceActivity extends BaseActivity implements View.OnClickListener {

    private NumberPicker miniDetectFaceNp;
    private NumberPicker miniTrackFaceNp;
    private Button saveBtn;

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_set_mini_face;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.set_mini_face;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        miniDetectFaceNp = findViewById(R.id.mini_detect_face_np);
        miniDetectFaceNp.setMinValue(DEFAULT_MINI_DETECT_FACE);
        miniDetectFaceNp.setMaxValue(DEFAULT_MAX_DETECT_FACE);
        miniTrackFaceNp = findViewById(R.id.mini_track_face_np);
        miniTrackFaceNp.setMinValue(DEFAULT_MINI_TRACK_FACE);
        miniTrackFaceNp.setMaxValue(DEFAULT_MAX_TRACK_FACE);
        saveBtn = findViewById(R.id.save_btn);
        saveBtn.setOnClickListener(this);
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int miniDetectFace = miniDetectFaceNp.getValue();
        int miniTrackFace = miniTrackFaceNp.getValue();
        // 调用设置最小检测人脸接口设置最小人脸
        //TO DO
        // 调用设置最小追踪人脸接口设置最小人脸
        //TO DO
        Toast.makeText(this, R.string.set_mini_face_success, Toast.LENGTH_SHORT).show();
    }
}
