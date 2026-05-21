package com.freeview.facerecognizedemo.activity;

import android.util.Log;
import android.view.View;
import android.widget.Button;
import android.widget.Toast;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.utils.SharedPreferencesUtils;
import com.hjq.permissions.Permission;
import com.hjq.permissions.XXPermissions;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;


/**
 * @author lbh
 * @date 2023/04/25.
 * @description 首页
 */


public class MainActivity extends BaseActivity implements View.OnClickListener {

    private Button authBtn;
    private Button initFaceEngineBtn;
    private Button detectFaceBtn;
    private Button trackFaceBtn;
    private Button detectLiveBtn;
    private Button getFeatureBtn;
    private Button compareBtn;
    private Button setMiniFaceBtn;

    //private int track_video_width  = 240;   //人脸跟踪视频宽
    //private int track_video_height = 320;   //人脸跟踪视频高

    private int track_video_width  = 480;   //人脸跟踪视频宽
    private int track_video_height = 640;   //人脸跟踪视频高
    private int feature_size;               //特征码大小

    private static List<String> lst = new ArrayList<String>();  //初始化模型列表
    static {
        lst.add("face_detector.bin");
        lst.add("mask_detector.bin");
        lst.add("face_landmarker_mask_pts5.bin");
        lst.add("face_landmarker_pts5.bin");
        lst.add("face_landmarker_pts68.bin");
        lst.add("fas_first.bin");
        lst.add("fas_second.bin");
        lst.add("face_recognizer_light.bin");
    }

    /**
     * 主要权限请求码
     */
    private static final int REQUEST_CODE_MAIN = 100;

    /**
     * 设置布局
     *
     * @return
     */
    @Override
    public int setLayout() {
        return R.layout.activity_main;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.app_name;
    }

    /**
     * 初始化
     */
    @Override
    public void init() {
        authBtn = findViewById(R.id.auth_btn);
        authBtn.setOnClickListener(this);
        initFaceEngineBtn = findViewById(R.id.init_face_engine_btn);
        initFaceEngineBtn.setOnClickListener(this);
        detectFaceBtn = findViewById(R.id.detect_face_btn);
        detectFaceBtn.setOnClickListener(this);
        trackFaceBtn = findViewById(R.id.track_face_btn);
        trackFaceBtn.setOnClickListener(this);
        detectLiveBtn = findViewById(R.id.detect_live_btn);
        detectLiveBtn.setOnClickListener(this);
        getFeatureBtn = findViewById(R.id.get_feature_btn);
        getFeatureBtn.setOnClickListener(this);
        compareBtn = findViewById(R.id.compare_btn);
        compareBtn.setOnClickListener(this);
        setMiniFaceBtn = findViewById(R.id.set_mini_face_btn);
        setMiniFaceBtn.setOnClickListener(this);
        SharedPreferencesUtils.put(this, SharedPreferencesUtils.INIT_ENGINE,
                SharedPreferencesUtils.INIT_ENGINE_NOT);

    }

    /**
     * 按钮点击事件
     *
     * @param v
     */
    @Override
    public void onClick(View v) {
        int id = v.getId();
        if (id == R.id.auth_btn) {      //授权验证
            // 申请读写存储权限，网络权限，相机权限
            XXPermissions.with(this)           // https://github.com/lqwwql/xxpermissions
                    // 申请单个权限
                    //.permission(Permission.REQUEST_CODE_MAIN)
                    .permission(Permission.WRITE_EXTERNAL_STORAGE)
                    .permission(Permission.READ_EXTERNAL_STORAGE)
                    //.permission(Permission.INTERNET)
                    .permission(Permission.CAMERA)
                    ;
            checkAuth();
        } else if (id == R.id.init_face_engine_btn) {
            if (checkAuth()) {
                // 初始化算法引擎
                for(int i=0;i<lst.size();i++){
                    boolean mkdir_model = copyAssetAndWrite(lst.get(i));  //放在了缓存区
                }
                String dataPath = getCacheDir().getPath();
                Log.i("FaceRecognizeDemo", dataPath);
                String[] functions={"track","landmark5","landmark68","live","recognizer","maskDetect","maskLandmark5","bright","clarity","resolution","integrity"};
                //模型加载.
                boolean ret_init = DemoApplication.bovarFace.loadModel(dataPath,functions,track_video_width,track_video_height);
                if (ret_init){
                    Log.i("FaceRecognizeDemo", "模型加载完成");
                }
                else
                    Log.e("FaceRecognizeDemo", "模型加载失败");

                Toast.makeText(MainActivity.this, "初始化算法引擎完成",
                        Toast.LENGTH_SHORT).show();

                //模型加载后,设置参数
                //设置最小检测人脸
                DemoApplication.bovarFace.setMinFace(30);
                //DemoApplication.bovarFace.setMinFace(20);
                //设置最小跟踪人脸
                //bovarFace.setTrackMinFace(60);
                //设置活体检测阈值 清晰度默认0.3, 真实度默认0.90,在弱光环境,清晰度达不到0.3,活体检测判为无法判断,将值改为0.2
                DemoApplication.bovarFace.setLiveThreshold((float)0.3,(float)0.90);
                //获取特征码长度
                feature_size = DemoApplication.bovarFace.getFeatureSize();
                DemoApplication.init_flag = true;
            }
        } else if (id == R.id.detect_face_btn) {
            // 人脸检测
            if (checkAuth() && checkInitEngine()) {
                turn(DetectFaceActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        } else if (id == R.id.track_face_btn) {
            // 人脸跟踪
            if (checkAuth() && checkInitEngine()) {
                turn(TrackFaceActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        } else if (id == R.id.detect_live_btn) {
            // 检测活体
            if (checkAuth() && checkInitEngine()) {
                turn(DetectLiveActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        } else if (id == R.id.get_feature_btn) {
            // 特征值提取
            if (checkAuth() && checkInitEngine()) {
                turn(GetFaceFeatureActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        } else if (id == R.id.compare_btn) {
            // 人脸识别(特征值对比)
            if (checkAuth() && checkInitEngine()) {
                turn(CompareFeatureActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        } else if (id == R.id.set_mini_face_btn) {
            // 设置最小人脸
            if (checkAuth() && checkInitEngine()) {
                turn(SetMiniFaceActivity.class);
            }
            else
                Toast.makeText(MainActivity.this, R.string.init_face_engine_failed,
                        Toast.LENGTH_SHORT).show();
        }
    }

    /**
     * TO DO 检查授权
     *
     * @return
     */
    public boolean checkAuth() {
        return true;
    }

    /**
     * 检查初始化算法引擎
     *
     * @return
     */
    public boolean checkInitEngine() {
        return DemoApplication.init_flag;
    }

    //TODO 把assert文件写入系统中
    private boolean copyAssetAndWrite(String fileName){
        try {
            File cacheDir=getCacheDir();
            if (!cacheDir.exists()){
                cacheDir.mkdirs();
            }
            File outFile =new File(cacheDir,fileName);
            if (!outFile.exists()){
                boolean res=outFile.createNewFile();
                if (!res){
                    return false;
                }
            }else {
                if (outFile.length()>10){//表示已经写入一次
                    return true;
                }
            }
            InputStream is=getAssets().open(fileName);
            FileOutputStream fos = new FileOutputStream(outFile);
            byte[] buffer = new byte[1024];
            int byteCount;
            while ((byteCount = is.read(buffer)) != -1) {
                fos.write(buffer, 0, byteCount);
            }
            fos.flush();
            is.close();
            fos.close();
            return true;
        } catch (IOException e) {
            e.printStackTrace();
        }

        return false;
    }

}