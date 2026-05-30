//
// Created by Developer on 2020-02-23.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/system_properties.h>
#include "device.h"

namespace tbot{

    void Device::GetWmSize(int &wm_w, int& wm_h){
        FILE *p = popen("wm size", "r");
        if (p) {
            char line[100];
            fgets(line, 100, p);
            //LOG("getWMSize  shell > %s", line);
            wm_w = atoi(strstr(line, ":") + 1);
            wm_h = atoi(strstr(line, "x") + 1);
            pclose(p);
        }
    }

    int Device::getSDkVer(){
        char value[PROP_VALUE_MAX];
        __system_property_get("ro.build.version.sdk",value);
        return atoi(value);
    }

}
