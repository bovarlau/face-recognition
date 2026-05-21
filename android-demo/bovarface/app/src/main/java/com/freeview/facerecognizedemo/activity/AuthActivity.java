package com.freeview.facerecognizedemo.activity;

import android.widget.TextView;
import com.freeview.facerecognizedemo.R;
import com.freeview.facerecognizedemo.activity.presenter.AuthPresenter;
import com.freeview.facerecognizedemo.activity.view.AuthView;
import com.freeview.facerecognizedemo.utils.SharedPreferencesUtils;

/**
 * @author lbh
 * @date 2022/12/19.
 * @description 授权
 */

public class AuthActivity extends BaseActivity implements AuthView {

    private TextView resultTv;

    /**
     * 设置布局
     *
     * @return
     */
    @Override
    public int setLayout() {
        return R.layout.activity_auth;
    }

    /**
     * 设置标题
     * @return
     */
    @Override public int setTitle() {
        return R.string.auth;
    }

    /**
     * 初始化
     */
    @Override
    public void init() {
        resultTv = findViewById(R.id.result_tv);
        resultTv.setText(R.string.auth_wait);
        AuthPresenter authPresenter = new AuthPresenter(this);
        authPresenter.autoAuth();
    }

    /**
     * 授权成功
     */
    @Override
    public void authSuccess() {
        SharedPreferencesUtils.put(this, SharedPreferencesUtils.AUTH, SharedPreferencesUtils.AUTH_YES);
        resultTv.setText(R.string.auth_success);
    }

    /**
     * 授权失败
     */
    @Override
    public void authFailed(String msg) {
        SharedPreferencesUtils.put(this, SharedPreferencesUtils.AUTH, SharedPreferencesUtils.AUTH_NOT);
        resultTv.setText(msg);
    }
}
