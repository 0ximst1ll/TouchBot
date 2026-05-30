//
// Created by Developer on 2020-02-23.
//

#ifndef TOUCHBOT_DEVICE_H
#define TOUCHBOT_DEVICE_H

namespace tbot{

    class Device{
    public:
        static void GetWmSize(int &wm_w, int& wm_h);
        static int getSDkVer();
    };

}


#endif //TOUCHBOT_DEVICE_H
