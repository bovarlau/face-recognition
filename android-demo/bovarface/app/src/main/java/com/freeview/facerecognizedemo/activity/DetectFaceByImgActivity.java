package com.freeview.facerecognizedemo.activity;

import android.graphics.Bitmap;
import android.graphics.Rect;
import android.net.Uri;
import android.view.View;
import android.widget.Button;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.DetectFacePresenter;
import com.freeview.facerecognizedemo.activity.view.DetectFaceView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;
import com.linchaolong.android.imagepicker.ImagePicker;

/**
 * @author lbh
 * @date 2023/04/25.
 * @description 从图片中检测人脸
 */

public class DetectFaceByImgActivity extends BaseActivity
        implements DetectFaceView, View.OnClickListener {
    private ImageView demoFaceIv;
    private Button detectFaceBtn;
    private Bitmap demoImg;
    private TextView resultTv;
    private ImageView resultFaceIv;
    private DetectFacePresenter detectFacePresenter = new DetectFacePresenter(this);

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_detect_fac_by_img;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.detect_face_by_img;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        demoFaceIv = findViewById(R.id.demo_face_iv);
        detectFaceBtn = findViewById(R.id.detect_btn);
        detectFaceBtn.setOnClickListener(this);
        demoImg = BitmapUtils.getImageFromAssetsFile(this, "demo.jpg");
        demoFaceIv.setImageBitmap(demoImg);
        resultTv = findViewById(R.id.result_tv);
        resultFaceIv = findViewById(R.id.result_face_iv);
        demoFaceIv.setOnClickListener(this);
    }

    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.detect_btn) {
            detectFacePresenter.detectFaceByImg(demoImg);
        } else if (id == R.id.demo_face_iv) {
            imagePicker.startChooser(this, new ImagePicker.Callback() {
                @Override public void onPickImage(Uri imageUri) {
                }

                @Override public void onCropImage(Uri imageUri) {
                    if (imageUri != null) {
                        demoImg = BitmapUtils.getBitmapFromUri(DetectFaceByImgActivity.this,
                                imageUri);
                        if (demoImg != null) {
                            demoFaceIv.setImageBitmap(demoImg);
                        } else {
                            Toast.makeText(DetectFaceByImgActivity.this, R.string.select_img_null,
                                    Toast.LENGTH_SHORT).show();
                        }
                    } else {
                        Toast.makeText(DetectFaceByImgActivity.this, R.string.select_img_null,
                                Toast.LENGTH_SHORT).show();
                    }
                }
            });
        }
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
        detectFacePresenter.release();
    }

    /**
     * 检测人脸成功
     *
     * @param face
     */
    @Override public void detectFaceByImgSuccess(Bitmap face) {
        resultTv.setText(R.string.detect_face_has_face);
        resultFaceIv.setImageBitmap(face);
    }

    /**
     * 检测人脸失败/出错
     */
    @Override public void detectFaceByImgFailed() {
        resultTv.setText(R.string.detect_face_no_face);
    }

    @Override public void detectFaceByByteSuccess(Rect faceRect) {
    }

    @Override public void detectFaceByByteFailed() {
    }

    public void drawFaceBoxByImg(Rect faceRect) {
    }
    public void drawFaceBoxByByte(Rect faceRect) {
    }
}