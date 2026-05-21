package com.freeview.facerecognizedemo.activity;

import android.graphics.Bitmap;
import android.net.Uri;
import android.util.Log;
import android.view.View;
import android.widget.Button;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.DetectLivePresenter;
import com.freeview.facerecognizedemo.activity.view.DetectLiveView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;
import com.linchaolong.android.imagepicker.ImagePicker;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description 从图片中检测活体分数
 */

public class DetectLiveByImgActivity extends BaseActivity
        implements DetectLiveView, View.OnClickListener {

    private ImageView demoFaceIv;
    private Button detectFaceBtn;
    private Bitmap demoImg;
    private TextView resultTv;
    private DetectLivePresenter detectLivePresenter = new DetectLivePresenter(this);

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_detect_live_by_img;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.detect_live_by_img;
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
            detectLivePresenter.detectLiveByImg(demoImg);
        } else if (id == R.id.demo_face_iv) {
            imagePicker.startChooser(this, new ImagePicker.Callback() {
                @Override public void onPickImage(Uri imageUri) {

                }

                @Override public void onCropImage(Uri imageUri) {
                    if (imageUri != null) {

                        demoImg = BitmapUtils.getBitmapFromUri(DetectLiveByImgActivity.this, imageUri);
                        if (demoImg != null) {
                            demoFaceIv.setImageBitmap(demoImg);
                        } else {
                            Toast.makeText(DetectLiveByImgActivity.this, R.string.select_img_null,
                                    Toast.LENGTH_SHORT).show();
                        }
                    } else {
                        Toast.makeText(DetectLiveByImgActivity.this, R.string.select_img_null,
                                Toast.LENGTH_SHORT).show();
                    }
                }
            });
        }
    }

    /**
     * 检测活体分数成功
     *
     * @param liveflag
     */
    @Override public void detectLiveByImgSuccess(int liveflag) {
        if(liveflag == 0)
            resultTv.setText("活体检测结果: 真人");
        else if(liveflag == 1)
            resultTv.setText("活体检测结果: 假体");
        else if(liveflag == 2)
            resultTv.setText("活体检测结果: 无法判断");
        else if(liveflag == 3)
            resultTv.setText("活体检测结果: 正在检测");
    }

    /**
     * 检测活体分数失败/出错
     */
    @Override public void detectLiveByImgFailed() {
        resultTv.setText(R.string.detect_face_no_face);
    }

    @Override public void detectLiveByByteSuccess(int liveflag) {
    }

    @Override public void detectLiveByByteFailed() {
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