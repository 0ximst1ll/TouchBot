//
// Created by Developer on 2020-03-14.
//

#include <stdio.h>
#include <time.h>

#define LOGFILE "/sdcard/TouchBot/log/tb.log"


//目前比较简单，不考虑性能和多线程
void log_file(const char* script, const char* content){
    time_t rawtime;
    struct tm * timeinfo;
    char time_buffer [128]={0};
    time (&rawtime);
    timeinfo = localtime (&rawtime);
    strftime (time_buffer, sizeof(time_buffer),"[%Y-%m-%d %H:%M:%S]",timeinfo);

    FILE *fp;
    fp=fopen(LOGFILE,"at");
    if(fp != nullptr){
        fprintf(fp, "%s%s:%s\n", time_buffer, script, content);
        fclose(fp);
    }
}

