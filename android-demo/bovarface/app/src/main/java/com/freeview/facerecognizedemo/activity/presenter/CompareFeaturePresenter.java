package com.freeview.facerecognizedemo.activity.presenter;

import android.graphics.Bitmap;
import android.graphics.Rect;
import android.hardware.Camera;
import android.util.Log;
import android.widget.TableLayout;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.activity.view.CompareFeatureView;
import com.freeview.facerecognizedemo.utils.FeatureLoad;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * @author lbh
 * @date 2023/04/25.
 * @description: 特征值对比（识别）Presenter
 */

public class CompareFeaturePresenter extends BasePresenter implements Camera.PreviewCallback {

    private CompareFeatureView compareFeatureView;
    private Bitmap libPic;
    private Bitmap capPic;
    private boolean isDetect = false;
    private boolean isOK = true;
    private byte[] theData;
    private Bitmap bitmap;
    private ScheduledExecutorService scheduledExecutorService;
    private ExecutorService executorService;
    //private boolean openLive = false;
    private boolean openLive = false;
    //加载注册图片特征码
    //public float[] reg_fea = new float[512];
    public FeatureLoad[] regFea = new FeatureLoad[22];

    public CompareFeaturePresenter(CompareFeatureView compareFeatureView) {
        this.compareFeatureView = compareFeatureView;
        //yuv原始视频帧为640*480,需要转为480*640且右旋90度的Bitmap.
        bitmap = Bitmap.createBitmap(DemoApplication.yuv_video_height, DemoApplication.yuv_video_width,
                Bitmap.Config.ARGB_8888);
        scheduledExecutorService = Executors.newSingleThreadScheduledExecutor();
        // 控制每2秒识别一次
        scheduledExecutorService.scheduleAtFixedRate(new Runnable() {
            @Override public void run() {
                isOK = true;
            }
        }, 0, DEFAULT_PERIOD_TIME, TimeUnit.MILLISECONDS);
        executorService = Executors.newSingleThreadExecutor();
    }

    /**
     * 设置底库图片
     *
     * @param libPic
     */
    public void setLibPic(Bitmap libPic) {
        this.libPic = libPic;
    }

    /**
     * 设置抓拍图片
     *
     * @param capPic
     */
    public void setCapPic(Bitmap capPic) {
        this.capPic = capPic;
    }

    /**
     * 特征值对比（识别）
     * 调用特征值提取接口提取底库照片人脸的特征值和
     * 相机数据人脸的特征值，然后调用特征值对比接口
     * 进行对比识别
     *
     * @param data
     */
    public void recognize(final byte[] data) {
        executorService.execute(new Runnable() {
            @Override public void run() {

                try {
                    long begin = System.currentTimeMillis();
                    DemoApplication.bovarFace.YUV2BGR(data, DemoApplication.yuv_video_width, DemoApplication.yuv_video_height, bitmap);
                    //人脸检测
                    int[] ret_box = DemoApplication.bovarFace.detectFace(bitmap);
                    if(ret_box != null)
                    {
                        //画人脸框
                        Rect facerect = new Rect();
                        facerect.left = ret_box[0];
                        facerect.top = ret_box[1];
                        facerect.right = facerect.left + ret_box[2];
                        facerect.bottom = ret_box[1] + ret_box[3];
                        compareFeatureView.drawFaceBoxByRecognize(facerect);

                        //landmark5
                        double[] landmark5 =DemoApplication.bovarFace.landmark5(bitmap,ret_box); //特征点检测


                        if (openLive) {
                            // 如果打开了活体
                            int live_flag = DemoApplication.bovarFace.liveDetect(bitmap,ret_box,landmark5);
                            if (live_flag != 0)
                                compareFeatureView.detectLiveFailed();     // 活体不通过，返回
                            //return;
                            Log.i("FaceRecognizeDemo", String.format("live result is %d ", live_flag));
                        }
                        //特征提取
                        float[] feature = DemoApplication.bovarFace.extractFeature(bitmap,landmark5);
                        Log.i("FaceRecognizeDemo", String.format("face recognize runtime %d ms", System.currentTimeMillis() - begin));
                        //float score = DemoApplication.bovarFace.compareFeature(reg_fea,feature);

                        float score = 0.0f;
                        float tmpScore = 0.0f;
                        String matchName = "";

                        for(int i = 0; i < 22; i++)
                        {
                            tmpScore = DemoApplication.bovarFace.compareFeature(regFea[i].picFeature,feature);
                            if (tmpScore > score)
                            {
                                score = tmpScore;
                                matchName = regFea[i].picName;

                            }
                        }
                        Log.i("FaceRecognizeDemo", String.format("score is %f ", score));
                        Log.i("FaceRecognizeDemo", String.format("name is %s ", matchName));

                        compareFeatureView.compareFeatureSuccess(matchName,score);

                    } else {
                        compareFeatureView.compareFeatureFail();
                    }
                } catch (Exception ex) {
                    compareFeatureView.compareFeatureFail();
                } finally {
                    isDetect = false;
                }
            }
        });
    }

    /**
     * 释放资源
     */
    public void release() {
        if (libPic != null) {
            libPic.recycle();
            libPic = null;
        }
    }

    /**
     * 相机数据回调
     *
     * @param data
     * @param camera
     */
    @Override public void onPreviewFrame(byte[] data, Camera camera) {
        if (!isDetect && isOK) {
            isDetect = true;
            isOK = false;
            theData = data;
            recognize(theData);
        }
    }

    /**
     * 活体开关
     *
     * @param open
     */
    public void setOpenLive(boolean open) {
        openLive = open;
    }

    /**
     * 加载特征码文件/sdcard/bovarface/reg_lbh.bin
     *
     * @param  vArr 特征值数组 float[512]
     * @param  vPath 特征码文件路径
     */
    public void loadFeatureBin2Array(float[] vArr, String vPath) {
        FileInputStream fis = null;
        DataInputStream dis = null;
        try {
            //新建文件流
            fis = new FileInputStream(vPath);
            //新建数据流关联文件流
            dis = new DataInputStream(fis);

            //读取每个float到流里
            for (int i = 0; i < 512; i++) {
                // 写入到文件流里
                vArr[i] = dis.readFloat();
            }

            dis.close();
            fis.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    //遍历文件夹
    public static List<String> getFilesAllName(String path) {
        List<String> files = new ArrayList<>();
        File file = new File(path);
        File[] tempList = file.listFiles();
        for (File value : tempList) {
            if (value.isFile()) {
                files.add(value.getName());
            }
            if (value.isDirectory()) {
                getFilesAllName(value.getAbsolutePath());
            }
        }
        return files;
    }

    /**
     * 加载特征码文件/sdcard/bovarface/reg_fea/下所有特征码文件
     *
     * @param  feaArr 特征码结构体数组 FeatureLoad[]
     * @param  vPath 特征码文件路径
     */
    public void loadFeatures(FeatureLoad[] feaArr, String vPath) {
        FileInputStream fis = null;
        DataInputStream dis = null;
        try {

            List<String> regPicName = getFilesAllName(vPath);


            String[] array = regPicName.toArray(new String[regPicName.size()]);

            for (int i = 0; i<array.length;i++) {

                String regPicPath = vPath + array[i];
                String tmpName = array[i].substring(0, array[i].length() - 4) ;

                feaArr[i] = new FeatureLoad();
                feaArr[i].picID = i+1;
                feaArr[i].picName = tmpName;
                //System.out.print(feaArr[i].picID);
                //System.out.println(feaArr[i].picName);
                feaArr[i].picFeature = new float[1024];
                //新建文件流
                fis = new FileInputStream(regPicPath);
                //新建数据流关联文件流
                dis = new DataInputStream(fis);

                //读取每个float到流里
                for (int j = 0; j < 1024; j++) {
                    // 写入到文件流里
                    feaArr[i].picFeature[j] = dis.readFloat();
                }

                dis.close();
                fis.close();

            }

        } catch (Exception e) {
            e.printStackTrace();
            Log.e("CompareFeaturePresenter", "CompareFeaturePresenter e:" + e.getMessage());
        }
    }
}
