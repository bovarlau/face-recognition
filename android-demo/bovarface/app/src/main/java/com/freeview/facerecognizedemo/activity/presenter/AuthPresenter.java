package com.freeview.facerecognizedemo.activity.presenter;

import com.freeview.facerecognizedemo.activity.view.AuthView;

/**
 * @author lbh
 * @date 2023/04/25.
 * @description: 授权Presenter
 */

public class AuthPresenter extends BasePresenter {
    private AuthView authView;

    public AuthPresenter(AuthView authView) {
        this.authView = authView;
    }

    /**
     * TO DO授权
     */
    public void autoAuth() {
        //TO DO
    }
}
