package com.freeview.facerecognizedemo.activity;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PixelFormat;
import android.graphics.PorterDuff;
import android.graphics.Rect;
import android.support.annotation.NonNull;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.Button;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;
import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.TrackFacePresenter;
import com.freeview.facerecognizedemo.activity.view.TrackFaceView;
import com.freeview.facerecognizedemo.utils.CameraUtils;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description: 追踪人脸
 */

public class TrackFaceActivity extends BaseActivity
        implements TrackFaceView, SurfaceHolder.Callback, View.OnClickListener {

    private SurfaceHolder surfaceHolder;           //画框SurfaceHolder
    private SurfaceHolder surfaceHolderPreview;    //预览SurfaceHolder
    private SurfaceView previewSv;                 //预览Surfaceview
    private SurfaceView faceSv;                    //画框Surfaceview
    private Paint mFaceRectPaint;
    private Button changeBtn;
    private Button rotateRecognizeBtn;
    private TextView resultTv;
    private ImageView resultFaceIv;
    private TrackFacePresenter trackFacePresenter = new TrackFacePresenter(this);

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_track_face;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.track_face;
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

        changeBtn.setText(String.format(getString(R.string.change_camera), DemoApplication.cameraId));
        rotateRecognizeBtn.setText(String.format(getString(R.string.rotate_recognize_camera), DemoApplication.recognizeDegree));
        if (CameraUtils.getCameraNum() < 2) {
            changeBtn.setVisibility(View.GONE);
        }

        mFaceRectPaint = new Paint();
        mFaceRectPaint.setColor(Color.argb(150, 0, 255, 0));
        mFaceRectPaint.setStrokeWidth(5);
        mFaceRectPaint.setStyle(Paint.Style.STROKE);
    }

    /**
     * 页面销毁
     */
    @Override protected void onDestroy() {
        super.onDestroy();
        trackFacePresenter.release();
    }

    /**
     * 检测人脸成功
     *
     * @param faceId
     */
    @Override public void trackFaceSuccess(final String faceId) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(String.format(getString(R.string.track_face_has_face), faceId));
                //resultFaceIv.setImageBitmap(face);
            }
        });
    }

    /**
     * 检测人脸失败/出错
     */
    @Override public void trackFaceFailed() {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(R.string.track_face_no_face);
            }
        });
    }

    @Override public void surfaceCreated(SurfaceHolder holder) {
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
        surfaceHolderPreview= holder;
        openCamera();
    }

    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        CameraUtils.stopPreview();
        CameraUtils.closeCamera();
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
            CameraUtils.startPreview(trackFacePresenter);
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
    public void drawFaceBoxByByte(Rect faceRect) {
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