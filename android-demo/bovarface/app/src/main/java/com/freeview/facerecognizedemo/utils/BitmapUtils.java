package com.freeview.facerecognizedemo.utils;

import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.*;
import android.net.Uri;
import android.provider.MediaStore;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description: 图片Bitmap工具类
 */

public class BitmapUtils {
    /**
     * 读取Assets文件夹中的图片资源
     *
     * @param context
     * @param fileName 图片名称
     * @return
     */
    public static Bitmap getImageFromAssetsFile(Context context, String fileName) {
        AssetManager am = context.getResources().getAssets();
        Bitmap input = null;
        try {
            InputStream is = am.open(fileName);
            input = BitmapFactory.decodeStream(is);
            is.close();
        } catch (IOException e) {
            e.printStackTrace();
        }
        return input;
    }

    /**
     * 裁剪图片
     *
     * @param bitmap
     * @param faceRect
     * @return
     */
    public static Bitmap cutBitmap(Bitmap bitmap, Rect faceRect) {
        Bitmap output = null;
        try {
            output = Bitmap.createBitmap(bitmap.getWidth(), bitmap.getHeight(),
                    Bitmap.Config.ARGB_8888);
            Canvas canvas = new Canvas(output);
            final Paint paint = new Paint();
            final Rect rect =
                    new Rect(faceRect.left, faceRect.top, faceRect.right, faceRect.bottom);
            final RectF rectF = new RectF(rect);
            paint.setAntiAlias(true);
            canvas.drawARGB(0, 0, 0, 0);
            canvas.drawRect(rectF, paint);
            paint.setXfermode(new PorterDuffXfermode(PorterDuff.Mode.SRC_IN));
            canvas.drawBitmap(bitmap, rect, rect, paint);
        } catch (Exception e) {
            e.printStackTrace();
        } finally {
            return output;
        }
    }

    /**
     * @param data
     * @return
     */
    public static Bitmap getCameraPreviewPicWithoutSave(byte[] data, float rotateDegrees) {
        final YuvImage image = new YuvImage(data, ImageFormat.NV21, 640, 480, null);
        ByteArrayOutputStream os = new ByteArrayOutputStream(data.length);
        if (!image.compressToJpeg(new Rect(0, 0, 640, 480), 100, os)) {
            return null;
        }
        byte[] tmp = os.toByteArray();
        BitmapFactory.Options options = setBitmapFactoryOption(640 / 2, 480 / 2);
        Bitmap bmp = BitmapFactory.decodeByteArray(tmp, 0, tmp.length, options);
        Bitmap rotateBitmap = rotateBitmap(bmp, rotateDegrees);
        if (!bmp.isRecycled()) {
            bmp.recycle();
        }
        return rotateBitmap;
    }

    /**
     * 计算bitmap 预防oom
     *
     * @param width
     * @param height
     * @return
     */
    public static BitmapFactory.Options setBitmapFactoryOption(int width, int height) {
        final BitmapFactory.Options options = new BitmapFactory.Options();
        options.inJustDecodeBounds = true;
        int scale = getScale(options, width, height);
        options.inSampleSize = scale;
        options.inPreferredConfig = Bitmap.Config.RGB_565;
        options.inJustDecodeBounds = false;
        return options;
    }

    /**
     * 缩放图片
     *
     * @param bitmap
     * @param newWidth
     * @param newHeight
     * @param recycle
     * @return
     */
    public static Bitmap scaleBitmap(Bitmap bitmap, int newWidth, int newHeight, boolean recycle) {
        int width = bitmap.getWidth();
        int height = bitmap.getHeight();
        float scaleWidth = ((float) newWidth) / width;
        float scaleHeight = ((float) newHeight) / height;
        // 取得想要缩放的matrix参数
        Matrix matrix = new Matrix();
        matrix.postScale(scaleWidth, scaleHeight);
        Bitmap scaleBitmap = Bitmap.createBitmap(
                bitmap, 0, 0, width, height, matrix, true);
        return scaleBitmap;
    }

    /**
     * Bitmap旋转
     */
    public static Bitmap rotateBitmap(Bitmap origin, float degrees) {
        if (origin == null) {
            return null;
        }
        int width = origin.getWidth();
        int height = origin.getHeight();
        Matrix matrix = new Matrix();
        matrix.setRotate(degrees);
        // 围绕原地进行旋转
        Bitmap newBM = Bitmap.createBitmap(origin, 0, 0, width, height, matrix, true);
        return newBM;
    }

    /**
     * 获取缩放比
     *
     * @param op
     * @param w
     * @param h
     * @return
     */
    public static int getScale(BitmapFactory.Options op, int w, int h) {
        int width = op.outWidth;
        int height = op.outHeight;
        int scale = 1;
        if (width > w || height > h) {
            int wRatio = Math.round(width / w);
            int hRatio = Math.round(height / h);
            scale = wRatio > hRatio ? hRatio : wRatio;
        }
        return scale;
    }

    /**
     * 读取uri所在的图片
     *
     * @param context
     * @param uri
     * @return
     */
    public static Bitmap getBitmapFromUri(Context context, Uri uri) {
        try {
            Bitmap bitmap = MediaStore.Images.Media.getBitmap(context.getContentResolver(), uri);
            return bitmap;
        } catch (Exception e) {
            e.printStackTrace();
            return null;
        }
    }
}
