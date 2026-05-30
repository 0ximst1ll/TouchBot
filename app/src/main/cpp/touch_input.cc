//
// Created by Developer on 2020-02-22.
//

#include <fcntl.h>
#include <string.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <unistd.h>
#include <stdio.h>
#include <linux/fb.h>
#include <sys/uio.h>

#include <logging.h>

#include "touch_input.h"
#include "touch_input.h"

#define T_SYN		0x0;
#define T_KEY		0x1;
#define T_SYN_MT_REPORT 0x2;
#define T_ABS		0x3;
#define T_SLOT		0x2f;
#define T_X		0x35;
#define T_Y		0x36;
#define T_TRACKING_ID	0x39;
#define T_TOUCH_MAJOR	0x030;
#define T_TOUCH_MINOR	0x031;
#define T_PRESSURE	0x3a;
#define T_BTN_TOUCH	0x14a

namespace tbot{


    //TODO 屏幕缩放
    //https://github.com/openstf/minitouch/blob/master/jni/minitouch/minitouch.c
    void TouchInput::touchInputDown(int fd, int id, int x, int y) {
        ssize_t ret;
        struct iovec iov[8];
        struct input_event event_SLOT;
        struct input_event event_BTN_TOUCH;
        struct input_event event_TRACKING_ID;
        struct input_event event_TOUCH_MAJOR;
        struct input_event event_TOUCH_MINOR;
        struct input_event event_MT_PRESSURE;
        struct input_event event_x;
        struct input_event event_y;
        struct input_event event_SYN;
        memset(&event_SLOT, 0, sizeof(event_SLOT));
        memset(&event_TRACKING_ID, 0, sizeof(event_TRACKING_ID));
        memset(&event_BTN_TOUCH, 0, sizeof(event_BTN_TOUCH));
        memset(&event_TOUCH_MAJOR, 0, sizeof(event_TOUCH_MAJOR));
        memset(&event_MT_PRESSURE, 0, sizeof(event_MT_PRESSURE));
        memset(&event_x, 0, sizeof(event_x));
        memset(&event_y, 0, sizeof(event_y));
        memset(&event_SYN, 0, sizeof(event_SYN));

        event_SLOT.type = T_ABS;
        event_SLOT.code = T_SLOT;
        event_SLOT.value = id;

        event_BTN_TOUCH.type = T_KEY;
        event_BTN_TOUCH.code = T_BTN_TOUCH;
        event_BTN_TOUCH.value = 0x1;

        event_TRACKING_ID.type = T_ABS;
        event_TRACKING_ID.code = T_TRACKING_ID;
        event_TRACKING_ID.value = id;

        event_TOUCH_MAJOR.type = T_ABS;
        event_TOUCH_MAJOR.code = T_TOUCH_MAJOR;
        event_TOUCH_MAJOR.value = 0x4;

        event_MT_PRESSURE.type = T_ABS;
        event_MT_PRESSURE.code = T_PRESSURE;
        event_MT_PRESSURE.value = 0x30;

        event_x.type = T_ABS;
        event_x.code = T_X;
        event_x.value = x;

        event_y.type = T_ABS;
        event_y.code = T_Y;
        event_y.value = y;

        event_SYN.type = T_SYN;
        event_SYN.code = T_SYN;
        event_SYN.value = T_SYN;


        iov[0].iov_base = &event_SLOT;
        iov[0].iov_len = sizeof(event_SLOT);

        iov[1].iov_base = &event_TRACKING_ID;
        iov[1].iov_len = sizeof(event_TRACKING_ID);


        iov[2].iov_base = &event_BTN_TOUCH;
        iov[2].iov_len = sizeof(event_BTN_TOUCH);


        iov[3].iov_base = &event_TOUCH_MAJOR;
        iov[3].iov_len = sizeof(event_TOUCH_MAJOR);

        iov[4].iov_base = &event_MT_PRESSURE;
        iov[4].iov_len = sizeof(event_MT_PRESSURE);

        iov[5].iov_base = &event_x;
        iov[5].iov_len = sizeof(event_x);

        iov[6].iov_base = &event_y;
        iov[6].iov_len = sizeof(event_y);

        iov[7].iov_base = &event_SYN;
        iov[7].iov_len = sizeof(event_SYN);
        writev(fd, iov, 8);


        /*write(fd, &event_SLOT, sizeof(event_SLOT));
         * write(fd, &event_TRACKING_ID, sizeof(event_TRACKING_ID));
         * write(fd, &event_TOUCH_MAJOR, sizeof(event_TOUCH_MAJOR));
         * write(fd, &event_MT_PRESSURE, sizeof(event_MT_PRESSURE));
         * write(fd, &event_x, sizeof(event_x));
         * write(fd, &event_y, sizeof(event_y));
         * write(fd, &event_SYN, sizeof(event_SYN));*/
    }

    void TouchInput::touchInputMove(int fd, int id, int x, int y) {
        /* int fd; */
        ssize_t ret;
        struct iovec iov[6];

        struct input_event event_SLOT;
        struct input_event event_T_TOUCH_MAJOR;
        struct input_event event_MT_PRESSURE;
        struct input_event event_x;
        struct input_event event_y;
        struct input_event event_TRACKING_ID;
        struct input_event event_SYN;
        T_SYN_MT_REPORT


        /* fd = open(device_touchscreen_path, O_RDWR);
         * if(fd < 0) {
         *    fprintf(stderr, "could not open %s\n",  strerror(errno));
         *    return 1;
         * }*/
        memset(&event_T_TOUCH_MAJOR, 0, sizeof(event_T_TOUCH_MAJOR));

        memset(&event_SLOT, 0, sizeof(event_SLOT));
        memset(&event_MT_PRESSURE, 0, sizeof(event_MT_PRESSURE));
        memset(&event_x, 0, sizeof(event_x));
        memset(&event_y, 0, sizeof(event_y));
        memset(&event_TRACKING_ID, 0, sizeof(event_TRACKING_ID));
        memset(&event_SYN, 0, sizeof(event_SYN));

        event_SLOT.type = T_ABS;
        event_SLOT.code = T_SLOT;
        event_SLOT.value = id;

        event_T_TOUCH_MAJOR.type = T_ABS;
        event_T_TOUCH_MAJOR.code = T_TOUCH_MAJOR;
        event_T_TOUCH_MAJOR.value = id;

        event_MT_PRESSURE.type = T_ABS;
        event_MT_PRESSURE.code = T_PRESSURE;
        event_MT_PRESSURE.value = 0x30;

        event_x.type = T_ABS;
        event_x.code = T_X;
        event_x.value = x;

        event_y.type = T_ABS;
        event_y.code = T_Y;
        event_y.value = y;

        event_SYN.type = T_SYN;
        event_SYN.code = T_SYN;
        event_SYN.value = T_SYN;


        iov[0].iov_base = &event_SLOT;
        iov[0].iov_len = sizeof(event_SLOT);

        iov[1].iov_base = &event_T_TOUCH_MAJOR;
        iov[1].iov_len = sizeof(event_T_TOUCH_MAJOR);

        iov[2].iov_base = &event_MT_PRESSURE;
        iov[2].iov_len = sizeof(event_MT_PRESSURE);

        iov[3].iov_base = &event_x;
        iov[3].iov_len = sizeof(event_x);

        iov[4].iov_base = &event_y;
        iov[4].iov_len = sizeof(event_y);

        iov[5].iov_base = &event_SYN;
        iov[5].iov_len = sizeof(event_SYN);
        writev(fd, iov, 6);


        /* write(fd, &event_T_TOUCH_MAJOR, sizeof(event_T_TOUCH_MAJOR));
         * write(fd, &event_x, sizeof(event_x));
         * write(fd, &event_y, sizeof(event_y));
         * write(fd, &event_SYN, sizeof(event_SYN));*/
    }

    void TouchInput::touchInputUp(int fd, int id, int x, int y) {
        /* int fd; */
        ssize_t ret;
        struct iovec iov[4];
        struct input_event event_SLOT;
        struct input_event event_TRACKING_ID_Off;
        struct input_event event_BTN_TOUCH;
        struct input_event event_SYN;


        /*fd = open(device_touchscreen_path, O_RDWR);
         * if(fd < 0) {
         *  fprintf(stderr, "could not open %s\n",  strerror(errno));
         *  return 1;
         * }*/
        memset(&event_SLOT, 0, sizeof(event_SLOT));
        memset(&event_TRACKING_ID_Off, 0, sizeof(event_TRACKING_ID_Off));
        memset(&event_BTN_TOUCH, 0, sizeof(event_BTN_TOUCH));
        memset(&event_SYN, 0, sizeof(event_SYN));

        event_SLOT.type = T_ABS;
        event_SLOT.code = T_SLOT;
        event_SLOT.value = id;

        event_TRACKING_ID_Off.type = T_ABS;
        event_TRACKING_ID_Off.code = T_TRACKING_ID;
        event_TRACKING_ID_Off.value = 0xFFFFFFFF;


        event_BTN_TOUCH.type = T_KEY;
        event_BTN_TOUCH.code = T_BTN_TOUCH;
        event_BTN_TOUCH.value = 0x0; /* up */

        event_SYN.type = T_SYN;
        event_SYN.code = T_SYN;
        event_SYN.value = T_SYN;

        iov[0].iov_base = &event_SLOT;
        iov[0].iov_len = sizeof(event_SLOT);

        iov[1].iov_base = &event_TRACKING_ID_Off;
        iov[1].iov_len = sizeof(event_TRACKING_ID_Off);

        iov[2].iov_base = &event_BTN_TOUCH;
        iov[2].iov_len = sizeof(event_BTN_TOUCH);

        iov[3].iov_base = &event_SYN;
        iov[3].iov_len = sizeof(event_SYN);
        writev(fd, iov, 4);

        /*  write(fd, &event_SLOT, sizeof(event_SLOT));
         * write(fd, &event_TRACKING_ID_Off, sizeof(event_TRACKING_ID_Off));
         * write(fd, &event_SYN, sizeof(event_SYN));*/
    }
}
