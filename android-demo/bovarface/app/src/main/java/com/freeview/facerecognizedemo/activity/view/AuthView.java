package com.freeview.facerecognizedemo.activity.view;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description: 授权View
 */

public interface AuthView {
    /**
     * 授权成功
     */
    void authSuccess();

    /**
     * 授权失败
     *
     * @param msg
     */
    void authFailed(String msg);
}
