package com.lxyxlx.touchbot;


import android.util.Log;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.io.UnsupportedEncodingException;
import java.net.HttpURLConnection;
import java.net.ProtocolException;
import java.net.URL;
import java.security.KeyManagementException;
import java.security.NoSuchAlgorithmException;
import java.security.SecureRandom;
import java.security.cert.CertificateException;
import java.security.cert.X509Certificate;

import javax.net.ssl.HostnameVerifier;
import javax.net.ssl.HttpsURLConnection;
import javax.net.ssl.SSLContext;
import javax.net.ssl.SSLSession;
import javax.net.ssl.TrustManager;
import javax.net.ssl.X509TrustManager;

public class HttpManager {


    private static HostnameVerifier hostnameVerifier = new HostnameVerifier() {

        @Override
        public boolean verify(String hostname, SSLSession session) {
            // TODO Auto-generated method stub
            return true;
        }
    };

    private static TrustManager trustManagers = new X509TrustManager() {

        @Override
        public void checkClientTrusted(X509Certificate[] chain, String authType) throws CertificateException {
        }

        @Override
        public void checkServerTrusted(X509Certificate[] chain, String authType) throws CertificateException {

        }

        @Override
        public X509Certificate[] getAcceptedIssuers() {
            return new X509Certificate[0];
        }
    };

    //TODO 适配各种Content-Type
    //TODO 返回code header body
    //TODO 编码格式
    public static HttpResponse postFrom(String path, String params) {
        String str2 = "";
        HttpURLConnection httpURLConnection = null;
        TrustManager[] trustManagerArr = new TrustManager[]{trustManagers};
        SSLContext sc = null;
        try {
            URL url = new URL(path);
            //String urlEncodeParams = URLEncoder.encode(params, "utf-8");
            sc = SSLContext.getInstance("TLS");
            sc.init(null,  trustManagerArr, new SecureRandom());
            HttpsURLConnection.setDefaultSSLSocketFactory(sc.getSocketFactory());
            if ("https".equals(url.getProtocol().toLowerCase())) {
                httpURLConnection = (HttpURLConnection) url.openConnection();
                ((HttpsURLConnection) httpURLConnection).setHostnameVerifier(hostnameVerifier);
            } else {
                httpURLConnection = (HttpURLConnection) url.openConnection();
            }
            //TODO 通用提交方式
            httpURLConnection.setRequestProperty("Content-Type", "application/x-www-form-urlencoded");
            httpURLConnection.setConnectTimeout(10000);
            httpURLConnection.setReadTimeout(5000);
            httpURLConnection.setDoOutput(true);
            httpURLConnection.setRequestMethod("POST");
            //这里会卡死
            OutputStream outputStream = httpURLConnection.getOutputStream();
            outputStream.write(params.getBytes());
            outputStream.flush();
            int responseCode = httpURLConnection.getResponseCode();
            if (responseCode != 200) {
                //TODO
                return new HttpResponse(responseCode, "", "");
            }
            InputStream inputStream = httpURLConnection.getInputStream();
            BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(inputStream, "utf-8"));
            StringBuilder stringBuilder = new StringBuilder();
            while (true) {
                String readLine = bufferedReader.readLine();
                if (readLine != null) {
                    Log.d(Config.TAG, readLine);
                    stringBuilder.append(readLine);
                } else {
                    inputStream.close();
                    outputStream.close();
                    return new HttpResponse(responseCode, "", stringBuilder.toString());
                }
            }
        } catch (NoSuchAlgorithmException e) {
            e.printStackTrace();
        } catch (UnsupportedEncodingException e) {
            e.printStackTrace();
        } catch (KeyManagementException e) {
            e.printStackTrace();
        } catch (ProtocolException e) {
            e.printStackTrace();
        } catch (IOException e) {
            e.printStackTrace();
        }finally {
            if(httpURLConnection != null){
                httpURLConnection.disconnect();
            }
        }
        return new HttpResponse(0, "", "");
    }
//
//    public static StringBuffer getRequestData(Map<String, String> params, String encode) {
//        StringBuffer stringBuffer = new StringBuffer();            //存储封装好的请求体信息
//        try {
//            for (Map.Entry<String, String> entry : params.entrySet()) {
//                stringBuffer.append(entry.getKey())
//                        .append("=")
//                        .append(URLEncoder.encode(entry.getValue(), encode))
//                        .append("&");
//            }
//            stringBuffer.deleteCharAt(stringBuffer.length() - 1);   // 删除最后一个"&"
//        } catch (Exception e) {
//            e.printStackTrace();
//        }
//        return stringBuffer;
//    }

}
