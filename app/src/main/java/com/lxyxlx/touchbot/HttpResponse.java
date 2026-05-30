package com.lxyxlx.touchbot;

//TODO 改进实现？
public class HttpResponse {
    private int code;
    private String body;
    private String header;

    public HttpResponse(int code, String header, String body){
        this.code = code;
        this.header = header;
        this.body = body;
    }

    public int getCode() {
        return code;
    }

    public String getHeader() {
        return header;
    }

    public String getBody() {
        return body;
    }
}
