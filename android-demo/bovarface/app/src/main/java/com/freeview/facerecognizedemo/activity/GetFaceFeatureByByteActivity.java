package com.freeview.facerecognizedemo.activity;

import android.support.v7.widget.SwitchCompat;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.Button;
import android.widget.CompoundButton;
import android.widget.TextView;
import android.widget.Toast;
import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.GetFaceFeaturePresenter;
import com.freeview.facerecognizedemo.activity.view.GetFaceFeatureView;
import com.freeview.facerecognizedemo.utils.CameraUtils;
import com.freeview.facerecognizedemo.utils.FeatureUtils;

import java.util.ArrayList;

/**
 * @author lbh
 * @date 2022/04/27.
 * @description 从相机数据流中提取特征值
 */

public class GetFaceFeatureByByteActivity extends BaseActivity
        implements GetFaceFeatureView, SurfaceHolder.Callback, View.OnClickListener {

    private SwitchCompat multiSwitch;
    private SurfaceView faceSv;
    private Button changeBtn;
    private Button rotateRecognizeBtn;
    private TextView resultTv;
    private SurfaceHolder surfaceHolder;
    private GetFaceFeaturePresenter getFaceFeaturePresenter = new GetFaceFeaturePresenter(this);

    /**
     * 设置布局
     * @return
     */
    @Override public int setLayout() {
        return R.layout.activity_get_face_feature_by_byte;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.get_feature_by_byte;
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
        multiSwitch = findViewById(R.id.multi_switch);
        multiSwitch.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
            @Override public void onCheckedChanged(CompoundButton buttonView, boolean isChecked) {
                getFaceFeaturePresenter.setMulti(isChecked);
            }
        });
        multiSwitch.setChecked(false);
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

    @Override public void getFaceFeatureByImgSuccess(float[] feature) {
    }

    @Override public void getFaceFeaturesByImgSuccess(ArrayList<float[]> features) {

    }

    @Override public void getFaceFeatureByImgFailed() {
    }

    /**
     * 提取特征值成功 （单人脸）
     *
     * @param feature
     */
    @Override public void getFaceFeatureByByteSuccess(final float[] feature) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(String.format(getString(R.string.get_feature_length), FeatureUtils.encode(feature)));
            }
        });
    }

    /**
     * 提取特征值成功 （多人脸）
     *
     * @param features
     */
    @Override public void getFaceFeaturesByByteSuccess(final ArrayList<float[]> features) {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(String.format(getString(R.string.get_feature_length), features.size() + ""));
            }
        });
    }

    /**
     * 提取特征值失败
     */
    @Override public void getFaceFeatureByByteFailed() {
        runOnUiThread(new Runnable() {
            @Override public void run() {
                resultTv.setText(R.string.detect_face_no_face);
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
            CameraUtils.openCamera(DemoApplication.cameraId, surfaceHolder);
            DemoApplication.resultDegree = CameraUtils.setCameraOrientation(this, DemoApplication.cameraId);
            CameraUtils.startPreview(getFaceFeaturePresenter);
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