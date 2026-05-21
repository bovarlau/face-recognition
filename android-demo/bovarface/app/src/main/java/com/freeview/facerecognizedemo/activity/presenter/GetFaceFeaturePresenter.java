package com.freeview.facerecognizedemo.activity.presenter;

import static com.freeview.facerecognizedemo.activity.presenter.CompareFeaturePresenter.getFilesAllName;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.hardware.Camera;
import android.util.Log;

import com.freeview.facerecognizedemo.DemoApplication;
import com.freeview.facerecognizedemo.activity.view.GetFaceFeatureView;
import com.freeview.facerecognizedemo.utils.FeatureLoad;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

/**
 * @author lbh
 * @date 2023/04/27.
 * @description: 提取特征值Presenter
 */

public class GetFaceFeaturePresenter extends BasePresenter implements Camera.PreviewCallback {

    private GetFaceFeatureView getFaceFeatureView;
    private boolean isDetect = false;
    private boolean isOK = true;
    private byte[] theData;
    private Bitmap bitmap;
    private ScheduledExecutorService scheduledExecutorService;
    private ExecutorService executorService;
    private boolean isMulti = false;
    public FeatureLoad[] regFea = new FeatureLoad[22];

    public GetFaceFeaturePresenter(GetFaceFeatureView getFaceFeatureView) {
        this.getFaceFeatureView = getFaceFeatureView;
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
     * 从图片中提取特征值
     * 调用提取特征值接口，获得图片中的人脸的特征值
     *
     * @param bitmap
     */
    public void getFaceFeatureByImg(Bitmap bitmap) {

        try {
            if (isMulti) {
                //TO DO,提取多人模式的特征值
            } else {
                //TO DO测试,提取/sdcard/bovarface/reg_pic文件夹下所有图片的特征码,保存到/sdcard/bovarface/reg_fea/文件夹下.
                //List<String> regPicName = getFilesAllName("/sdcard/bovarface/reg_pic");
                //String[] array = regPicName.toArray(new String[0]);
                //for (String s : array) {
                //    String regPicPath = "/sdcard/bovarface/reg_pic/" + s;
                //    String tmp = s.substring(0, s.length() - 4) + ".bin";
                //    String feaPicPath = "/sdcard/bovarface/reg_fea/" + tmp;
                //    System.out.println(regPicPath);
                //    System.out.println(feaPicPath);
                //    Bitmap loadBitmap = BitmapFactory.decodeFile(regPicPath);

                    //人脸检测
                    int[] ret_box = DemoApplication.bovarFace.detectFace(bitmap);
                    //int[] ret_box = DemoApplication.bovarFace.detectFace(loadBitmap);
                    if (ret_box != null) {
                        //landmark5
                        //long begin = System.currentTimeMillis();
                        double[] landmark5 = DemoApplication.bovarFace.landmark5(bitmap, ret_box); //特征点检测
                        //double[] landmark5 = DemoApplication.bovarFace.landmark5(loadBitmap, ret_box); //特征点检测
                        //Log.i("FaceRecognizeDemo", String.format("image detect landmark5 runtime %d ms", System.currentTimeMillis() - begin));
                        //特征提取
                        long begin = System.currentTimeMillis();
                        float[] feature = DemoApplication.bovarFace.extractFeature(bitmap, landmark5);
                        //float[] feature = DemoApplication.bovarFace.extractFeature(loadBitmap, landmark5);
                        Log.i("FaceRecognizeDemo", String.format("image extract feature runtime %d ms", System.currentTimeMillis() - begin));
                        //保存特征码至/sdcard/fea.bin
                        //saveFloatArray2Bin(feature, "/sdcard/bovarface/reg_lbh.bin");
                        saveFloatArray2Bin(feature, "/sdcard/bovarface/tmp/jinmao_reg.bin");
                        //saveFloatArray2Bin(feature, feaPicPath);

                        //照片人脸比对
                        float score = 0.0f;
                        float tmpScore = 0.0f;
                        String matchName = "";

                        for (int i = 0; i < 1; i++) {
                            tmpScore = DemoApplication.bovarFace.compareFeature(regFea[i].picFeature, feature);
                            //Log.i("FaceRecognizeDemo", "feaload is:" + (tmpScore > score) + ",tmpScore:" + tmpScore + "---" + feaload );

                            if (tmpScore > score) {
                                score = tmpScore;
                                matchName = regFea[i].picName;
                            }
                        }
                        Log.i("FaceRecognizeDemo", String.format("score is %f ", score));
                        Log.i("FaceRecognizeDemo", String.format("name is %s ", matchName));

                        getFaceFeatureView.getFaceFeatureByImgSuccess(feature);
                    } else
                        getFaceFeatureView.getFaceFeatureByImgFailed();

                //}//end for TO DO测试


            }

        } catch (Exception ex) {
            getFaceFeatureView.getFaceFeatureByImgFailed();
        }
        finally {

        }
    }

    /**
     * 从相机数据流中提取人脸特征值
     * 调用提取特征值接口，获得相机数据流中的人脸的特征值
     *
     * @param data
     */
    public void getFaceFeatureByByte(final byte[] data) {
        executorService.execute(new Runnable() {
            @Override public void run() {

                try {
                    if (isMulti) {
                        //TO DO,提取多人模式的特征值
                    } else {
                        //YUV转BGR,并右旋90度
                        long begin = System.currentTimeMillis();
                        DemoApplication.bovarFace.YUV2BGR(data, DemoApplication.yuv_video_width, DemoApplication.yuv_video_height, bitmap);
                        //人脸检测
                        int[] ret_box = DemoApplication.bovarFace.detectFace(bitmap);

                        if(ret_box != null)
                        {
                            //landmark5
                            double[] landmark5 =DemoApplication.bovarFace.landmark5(bitmap,ret_box); //特征点检测
                            //特征提取
                            float[] feature = DemoApplication.bovarFace.extractFeature(bitmap,landmark5);
                            Log.i("FaceRecognizeDemo", String.format("video yuv2gbr + detect_face + landmark5 + extract_feature runtime %d ms", System.currentTimeMillis() - begin));
                            getFaceFeatureView.getFaceFeatureByByteSuccess(feature);
                        }
                    }
                } catch (Exception ex) {
                    getFaceFeatureView.getFaceFeatureByByteFailed();
                } finally {
                    isDetect = false;
                }
            }
        });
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
            getFaceFeatureByByte(theData);
        }
    }

    /**
     * TO DO,是否支持多人脸模式
     *
     * @param isMulti
     */
    public void setMulti(boolean isMulti) {
        this.isMulti = isMulti;
    }

    //TODO 保存特征码至txt文件
    public void saveFloatArray2File(float[] vArr, String vPath) {
        if (null == vArr) {
            return;
        }
        if (null == vPath || vPath.equals("")) {
            return;
        }
        File file = new File(vPath);  //存放数组数据的文件
        StringBuffer tBuffer = new StringBuffer();
        for (float val : vArr) {
            //保留6位小数，这里可以改为其他值
            tBuffer.append(String.format("%.6f", val));
            tBuffer.append(",");//以逗号分隔
        }
        try {
            FileWriter out = new FileWriter(file);  //文件写入流
            out.write(tBuffer.toString());//写文件
            out.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }


    /**
     * 保存特征码至bin文件
     *
     * @param  vArr 特征值数组
     * @param  vPath 保存文件路径
     */
    public void saveFloatArray2Bin(float[] vArr, String vPath) {
        FileOutputStream fos = null;
        DataOutputStream dos = null;
        try {
            //新建文件流
            fos = new FileOutputStream(vPath);
            //新建数据流关联文件流
            dos = new DataOutputStream(fos);

            //读取每个float到流里
            for (float f:vArr) {
                // 写入到文件流里
                dos.writeFloat(f);
            }

            // force bytes to the underlying stream
            dos.flush();
            fos.flush();

            dos.close();
            fos.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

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
            Log.e("GetFeaturePresenter", "GetFeaturePresenter e:" + e.getMessage());
        }
    }
}
