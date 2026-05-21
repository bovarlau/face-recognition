package com.freeview.facerecognizedemo.activity;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.graphics.PorterDuff;
import android.graphics.Rect;
import android.net.Uri;
import android.support.annotation.NonNull;
import android.support.v7.widget.SwitchCompat;
import android.util.Log;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.*;
import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.CompareFeaturePresenter;
import com.freeview.facerecognizedemo.activity.view.CompareFeatureView;
import com.freeview.facerecognizedemo.utils.BitmapUtils;
import com.freeview.facerecognizedemo.utils.CameraUtils;
import com.freeview.facerecognizedemo.utils.FeatureLoad;
import com.linchaolong.android.imagepicker.ImagePicker;

import java.util.List;

/**
 * @author lbh
 * @date 2023/04/27.
 * @description 特征值对比（识别）
 */

public class CompareFeatureActivity extends BaseActivity
        implements CompareFeatureView, SurfaceHolder.Callback, View.OnClickListener {

    private SurfaceHolder surfaceHolder;           //画框SurfaceHolder
    private SurfaceHolder surfaceHolderPreview;    //预览SurfaceHolder
    private SurfaceView previewSv;                 //预览Surfaceview
    private SurfaceView faceSv;                    //画框Surfaceview
    private Paint mFaceRectPaint;

    private ImageView demoFaceIv;
    private Bitmap demoImg;
    private Bitmap capImg;
    private Button changeBtn;
    private Button rotateRecognizeBtn;
    private TextView resultTv;
    private CompareFeaturePresenter compareFeaturePresenter = new CompareFeaturePresenter(this);
    private SwitchCompat liveSwitch;


    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_compare_feature;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.compare;
    }

    /**
     * 初始化
     */
    @Override public void init() {
        changeBtn = findViewById(R.id.change_btn);
        changeBtn.setOnClickListener(this);
        rotateRecognizeBtn = findViewById(R.id.rotate_recognize_btn);
        rotateRecognizeBtn.setOnClickListener(this);
        resultTv = findViewById(R.id.result_tv);

        faceSv = findViewById(R.id.face_sv);
        faceSv.setZOrderOnTop(true);
        faceSv.getHolder().setFormat(PixelFormat.TRANSLUCENT);
        surfaceHolder = faceSv.getHolder();
        surfaceHolder.addCallback(new SurfaceHolder.Callback() {
            @Override
            public void surfaceCreated(@NonNull SurfaceHolder holder) {

            }

            @Override
            public void surfaceChanged(@NonNull SurfaceHolder holder, int format, int width, int height) {

            }

            @Override
            public void surfaceDestroyed(@NonNull SurfaceHolder holder) {

            }
        });

        previewSv = findViewById(R.id.preview_sv);
        surfaceHolderPreview = previewSv.getHolder();
        surfaceHolderPreview.addCallback(this);


        liveSwitch = findViewById(R.id.live_switch);
        liveSwitch.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
            @Override public void onCheckedChanged(CompoundButton buttonView, boolean isChecked) {
                compareFeaturePresenter.setOpenLive(isChecked);
            }
        });
        liveSwitch.setChecked(false);
        changeBtn.setText(String.format(getString(R.string.change_camera), DemoApplication.cameraId));
        rotateRecognizeBtn.setText(String.format(getString(R.string.rotate_recognize_camera), DemoApplication.recognizeDegree));
        if (CameraUtils.getCameraNum() < 2) {
            changeBtn.setVisibility(View.GONE);
        }

        mFaceRectPaint = new Paint();
        mFaceRectPaint.setColor(Color.argb(150, 0, 255, 0));
        mFaceRectPaint.setStrokeWidth(5);
        mFaceRectPaint.setStyle(Paint.Style.STROKE);

        //加载注册图片特征码
        //compareFeaturePresenter.loadFeatureBin2Array(compareFeaturePresenter.reg_fea,"/sdcard/bovarface/reg_lbh.bin");
        compareFeaturePresenter.loadFeatures(compareFeaturePresenter.regFea,"/sdcard/bovarface/reg_fea/");

    }

    /**
     * 页面销毁
     */
    @Override protected void onDestroy() {
        super.onDestroy();
        compareFeaturePresenter.release();
    }

    @Override public void surfaceCreated(SurfaceHolder holder) {
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
        surfaceHolderPreview = holder;
        openCamera();
    }

    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        CameraUtils.stopPreview();
        CameraUtils.closeCamera();
    }

    /**
     * 特征值对比成功, 默认识别阈值0.48
     *
     * @param score
     */
    @Override public void compareFeatureSuccess(final String name, final float score) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                if(score >= DemoApplication.threshold)   //默认识别阈值
                    resultTv.setText(String.format("%s.识别分数:%f", name,score));
                //else
                    //resultTv.setText(String.format("识别分数:%f",score));
            }
        });
    }

    /**
     * 特征值对比失败/出错
     */
    @Override public void compareFeatureFail() {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(R.string.detect_face_no_face);
            }
        });
    }

    /**
     * 检测活体失败
     */
    @Override public void detectLiveFailed() {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(R.string.detect_live_failed);
            }
        });
    }


    /**
     * 按钮点击
     *
     * @param v
     */
    @Override public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.change_btn) {
            // 切换摄像头
            DemoApplication.cameraId = (DemoApplication.cameraId + 1) % 2;
            changeBtn.setText(String.format(getString(R.string.change_camera), DemoApplication.cameraId));
            openCamera();
        } else if (id == R.id.rotate_recognize_btn) {
            // 旋转识别角度
            DemoApplication.recognizeDegree = (DemoApplication.recognizeDegree + 90) % 360;
            rotateRecognizeBtn.setText(String.format(getString(R.string.rotate_recognize_camera), DemoApplication.recognizeDegree));
            if (CameraUtils.getCameraNum() < 2) {
                DemoApplication.resultDegree = (DemoApplication.recognizeDegree + 180) % 360;
            }
        }
    }

    /**
     * 打开相机
     */
    public void openCamera() {
        try {
            CameraUtils.stopPreview();
            CameraUtils.closeCamera();
            CameraUtils.openCamera(DemoApplication.cameraId, surfaceHolderPreview);
            DemoApplication.resultDegree = CameraUtils.setCameraOrientation(this, DemoApplication.cameraId);
            CameraUtils.startPreview(compareFeaturePresenter);
            if (CameraUtils.getCameraNum() < 2) {
                DemoApplication.resultDegree = (DemoApplication.recognizeDegree + 180) % 360;
            }
        } catch (Exception e) {
            e.printStackTrace();
            Toast.makeText(this, R.string.camera_open_error, Toast.LENGTH_SHORT).show();
            finish();
        }
    }

    /**
     * 绘制人脸框
     * @param faceRect 人脸框位置信息，左上角坐标(x,y),宽度和高度
     */
    public void drawFaceBoxByRecognize(Rect faceRect) {
        Canvas canvas = null;
        try {
            canvas = surfaceHolder.lockCanvas();
            if (canvas == null) {
                return;
            }
            canvas.drawColor(0, PorterDuff.Mode.CLEAR);
            if (faceRect != null) {
                canvas.drawRect(faceRect, mFaceRectPaint);
            }
        } catch (Exception e) {
            e.printStackTrace();
        } finally {
            if (canvas != null) {
                surfaceHolder.unlockCanvasAndPost(canvas);
            }
        }

    }
}