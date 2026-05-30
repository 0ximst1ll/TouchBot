package com.lxyxlx.touchbot;


public class ScriptBean implements Comparable<ScriptBean> {

    private String path;
    private String name;
    private String note;
    private long lastModifyTime;

    public ScriptBean(String path, String note, long lastModifyTime){
        this.path = path;
        this.name = path.substring(path.lastIndexOf("/")+1);
        this.note = note;
        this.lastModifyTime = lastModifyTime;
    }

    public String getName() {
        return name;
    }

    public String getPath(){
        return path;
    }

    public long getLastModifyTime(){
        return lastModifyTime;
    }


    @Override
    public int compareTo(ScriptBean o) {
            //return lastModifyTime > o.getLastModifyTime() ? 1 : lastModifyTime < o.getLastModifyTime()? -1 : 0;
        //按照降序排列，最新修改的在最前面
        return lastModifyTime < o.getLastModifyTime() ? 1 : lastModifyTime > o.getLastModifyTime()? -1 : 0;
    }

    @Override
    public boolean equals(Object obj) {
        if(obj == null){
            return false;
        }
        if(this.getClass() == obj.getClass()){
            ScriptBean s = (ScriptBean) obj;
            return path.equals(s.getPath());
        }else{
            return false;
        }
    }

    @Override
    public int hashCode() {
        return path.hashCode();
    }
}
