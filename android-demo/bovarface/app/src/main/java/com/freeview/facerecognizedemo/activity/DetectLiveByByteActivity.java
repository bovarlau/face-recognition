package com.freeview.facerecognizedemo.activity;

import android.graphics.Color;
import android.graphics.Paint;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;
import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.DetectLivePresenter;
import com.freeview.facerecognizedemo.activity.view.DetectLiveView;
import com.freeview.facerecognizedemo.utils.CameraUtils;

/**
 * @author lbh
 * @date 2023/04/26.
 * @description 从相机数据流中检测活体分数
 */

public class DetectLiveByByteActivity extends BaseActivity
        implements DetectLiveView, SurfaceHolder.Callback, View.OnClickListener {

    private SurfaceView faceSv;
    private Button changeBtn;
    private Button rotateRecognizeBtn;
    private TextView resultTv;
    private SurfaceHolder surfaceHolder;
    private Paint mFaceRectPaint;
    private DetectLivePresenter detectLivePresenter = new DetectLivePresenter(this);

    /**
     * 设置布局
     *
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_detect_live_by_byte;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.detect_live_by_byte;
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
        SurfaceHolder holder = faceSv.getHolder();
        holder.addCallback(this);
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

    @Override public void detectLiveByImgSuccess(int liveflag) {
    }

    @Override public void detectLiveByImgFailed() {
    }

    /**
     * 检测活体分数成功
     *
     * @param liveflag
     */
    @Override public void detectLiveByByteSuccess(final int liveflag) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                if(liveflag == 0)
                    resultTv.setText("活体检测结果: 真人");
                else if(liveflag == 1)
                    resultTv.setText("活体检测结果: 假体");
                else if(liveflag == 2)
                    resultTv.setText("活体检测结果: 无法判断");
                else if(liveflag == 3)
                    resultTv.setText("活体检测结果: 正在检测");
            }
        });
    }

    /**
     * 检测活体分数失败/出错
     */
    @Override public void detectLiveByByteFailed() {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(R.string.detect_face_no_face);
            }
        });
    }

    @Override public void surfaceCreated(SurfaceHolder holder) {
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
        surfaceHolder = holder;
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
            CameraUtils.openCamera(DemoApplication.cameraId, surfaceHolder);
            DemoApplication.resultDegree = CameraUtils.setCameraOrientation(this, DemoApplication.cameraId);
            CameraUtils.startPreview(detectLivePresenter);
            if (CameraUtils.getCameraNum() < 2) {
                DemoApplication.resultDegree = (DemoApplication.recognizeDegree + 180) % 360;
            }
        } catch (Exception e) {
            e.printStackTrace();
            Toast.makeText(this, R.string.camera_open_error, Toast.LENGTH_SHORT).show();
            finish();
        }
    }
}