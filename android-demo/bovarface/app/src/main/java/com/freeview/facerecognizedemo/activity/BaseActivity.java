package com.freeview.facerecognizedemo.activity;

import android.content.Intent;
import android.os.Bundle;
import android.support.v7.app.ActionBar;
import android.support.v7.app.AppCompatActivity;
import android.view.MenuItem;
import com.linchaolong.android.imagepicker.ImagePicker;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: Activity基类
 */

public abstract class BaseActivity extends AppCompatActivity {
    /**
     * 默认最小检测人脸大小，该值必须大于20
     */
    public static final int DEFAULT_MINI_DETECT_FACE = 40;
    /**
     * 默认最大检测人脸大小
     */
    public static final int DEFAULT_MAX_DETECT_FACE = 400;
    /**
     * 默认最小追踪人脸大小，该值必须大于20
     */
    public static final int DEFAULT_MINI_TRACK_FACE = 20;
    /**
     * 默认最大追踪人脸大小
     */
    public static final int DEFAULT_MAX_TRACK_FACE = 400;
    /**
     * 算法初始化成功
     */
    public static final int INIT_FACE_ENGINE_SUCCESS_CODE = 1;
    /**
     * 图片选择器
     */
    public ImagePicker imagePicker;

    /**
     * 设置布局
     *
     * @return
     */
    public abstract int setLayout();

    /**
     * 设置标题
     *
     * @return
     */
    public abstract int setTitle();

    /**
     * 初始化
     *
     * @return
     */
    public abstract void init();

    /**
     * 创建
     *
     * @param savedInstanceState
     */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(setLayout());
        imagePicker = new ImagePicker();
        // 设置标题和返回键
        ActionBar actionBar = getSupportActionBar();
        if(actionBar != null){
            actionBar.setTitle(setTitle());
            actionBar.setHomeButtonEnabled(true);
            actionBar.setDisplayHomeAsUpEnabled(true);
        }
        init();
    }

    /**
     * TitleBar点击事件
     * @param item
     * @return
     */
    @Override
    public boolean onOptionsItemSelected(MenuItem item) {
        switch (item.getItemId()) {
            case android.R.id.home:
                this.finish();
                return true;
        }
        return super.onOptionsItemSelected(item);
    }

    /**
     * 跳转另一个活动
     *
     * @param clazz
     */
    protected void turn(Class<?> clazz) {
        Intent intent = new Intent(this, clazz);
        startActivity(intent);
    }

    /**
     * 照片选择返回
     *
     * @param requestCode
     * @param resultCode
     * @param data
     */
    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        imagePicker.onActivityResult(this, requestCode, resultCode, data);
    }
}
