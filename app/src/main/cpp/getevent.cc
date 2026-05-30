//
// Created by Developer on 2020-02-25.
//

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/inotify.h>
#include <sys/poll.h>
#include <linux/input.h>
#include <unistd.h>
#include <dirent.h>

#include <list>
#include <pthread.h>

#include <logging.h>

#include "getevent.h"
#include "ipc.h"
#include "control.h"

//TODO 封装成TOUCH类

using std::list;

//屏幕高宽
int wm_w = 0;
int wm_h = 0;

int max_w = 0;
int max_h = 0;

//输入设备的路径
char *input_dev_path = NULL;

//操作记录集合
list<RecordEvent> keys;
//当前时间戳
int current_timestamp = 0;

//记录保存文件
FILE *recordFile;


//操作状态判断
bool is_move = false;
bool is_down = false;

//前一个坐标
int pre_x = -1, pre_y = -1;

static struct pollfd *ufds;
static char **device_names;
static int nfds;

static char **device_disnames;

enum {
    PRINT_DEVICE_ERRORS     = 1U << 0,
    PRINT_DEVICE            = 1U << 1,
    PRINT_DEVICE_NAME       = 1U << 2,
    PRINT_DEVICE_INFO       = 1U << 3,
    PRINT_VERSION           = 1U << 4,
    PRINT_POSSIBLE_EVENTS   = 1U << 5,
    PRINT_INPUT_PROPS       = 1U << 6,
    PRINT_HID_DESCRIPTOR    = 1U << 7,

    PRINT_ALL_INFO          = (1U << 8) - 1,

    PRINT_LABELS            = 1U << 16,
};

static int print_possible_events(int fd, int print_flags){
    uint8_t *bits = NULL;
    ssize_t bits_size = 0;
    const char* label;
    int i, j, k;
    int res, res2;

//    printf("  events:\n");
//    LOGD("  events:\n");
    for(i = EV_KEY; i <= EV_MAX; i++) { // skip EV_SYN since we cannot query its available codes
        int count = 0;
        while(1) {
            res = ioctl(fd, EVIOCGBIT(i, bits_size), bits);
            if(res < bits_size) {
                break;
            }
            bits_size = res + 16;
            bits = (uint8_t *)realloc(bits, bits_size * 2);
            if(bits == NULL) {
//                fprintf(stderr, "failed to allocate buffer of size %d\n", (int)bits_size);
//                LOGE("failed to allocate buffer of size %d\n", (int)bits_size);
                return 1;
            }
        }
        res2 = 0;
        switch(i) {
            case EV_SYN:
                label = "SYN";
                break;
            case EV_KEY:
                res2 = ioctl(fd, EVIOCGKEY(res), bits + bits_size);
                label = "KEY";
                break;
            case EV_REL:
                label = "REL";
                break;
            case EV_ABS:
                label = "ABS";
                break;
            case EV_MSC:
                label = "MSC";
                break;
            case EV_LED:
                res2 = ioctl(fd, EVIOCGLED(res), bits + bits_size);
                label = "LED";
                break;
            case EV_SND:
                res2 = ioctl(fd, EVIOCGSND(res), bits + bits_size);
                label = "SND";
                break;
            case EV_SW:
                res2 = ioctl(fd, EVIOCGSW(bits_size), bits + bits_size);
                label = "SW ";
                break;
            case EV_REP:
                label = "REP";
                break;
            case EV_FF:
                label = "FF ";
                break;
            case EV_PWR:
                label = "PWR";
                break;
            case EV_FF_STATUS:
                label = "FFS";
                break;
            default:
                res2 = 0;
                label = "???";
        }
        int value = -1;
        for(j = 0; j < res; j++) {
            for(k = 0; k < 8; k++) {
                if (bits[j] & 1 << k) {
                    char down;
                    if (j < res2 && (bits[j + bits_size] & 1 << k)) {
                        down = '*';
                    } else {
                        down = ' ';
                    }
                    if (count == 0) {
//                        printf("    %s (%04x):", label, i);
//                        LOGD("    %s (%04x):", label, i);
                    } else if ((count & (print_flags & PRINT_LABELS ? 0x3 : 0x7)) == 0 ||
                               i == EV_ABS) {
//                        printf("\n               ");
//                        LOGD("\n               ");
                    }
                    value = j * 8 + k;
                    if (i == EV_ABS) {
                        struct input_absinfo abs;
                        if (ioctl(fd, EVIOCGABS(j * 8 + k), &abs) == 0) {
//                            printf(" : value %d, min %d, max %d, fuzz %d, flat %d, resolution %d",
//                                   abs.value, abs.minimum, abs.maximum, abs.fuzz, abs.flat,
//                                   abs.resolution);
                            if (value == 0x0035) { // maxW
                                max_w = abs.maximum;
                            }
                            if (value == 0x0036) { // maxH
                                max_h = abs.maximum;
                            }
                        }
                    }
                    count++;
                }
            }
        }
        if(count) {
//            printf("\n");
//            LOGD("\n");
        }
    }
    free(bits);
    return 0;
}

static int open_device(const char *device, int print_flags)
{
    int version;
    int fd;
    int clkid = CLOCK_MONOTONIC;
    struct pollfd *new_ufds;
    char **new_device_names;
    char **new_device_disnames;
    char name[80];
    char location[80];
    char idstr[80];
    struct input_id id;

    fd = open(device, O_RDWR);
    if(fd < 0) {
        if(print_flags & PRINT_DEVICE_ERRORS) {
//            fprintf(stderr, "could not open %s, %s\n", device, strerror(errno));
//            LOGE("could not open %s, %s\n", device, strerror(errno));
        }
        return -1;
    }

    if(ioctl(fd, EVIOCGVERSION, &version)) {
        if(print_flags & PRINT_DEVICE_ERRORS) {
//            fprintf(stderr, "could not get driver version for %s, %s\n", device, strerror(errno));
//            LOGE("could not get driver version for %s, %s\n", device, strerror(errno));
        }
        return -1;
    }
    if(ioctl(fd, EVIOCGID, &id)) {
        if(print_flags & PRINT_DEVICE_ERRORS) {
//            LOGE("could not get driver id for %s, %s\n", device, strerror(errno));
        }
        return -1;
    }
    name[sizeof(name) - 1] = '\0';
    location[sizeof(location) - 1] = '\0';
    idstr[sizeof(idstr) - 1] = '\0';
    if(ioctl(fd, EVIOCGNAME(sizeof(name) - 1), &name) < 1) {
//        fprintf(stderr, "could not get device name for %s, %s\n", device, strerror(errno));
//        LOGE("could not get device name for %s, %s\n", device, strerror(errno));
        name[0] = '\0';
    }
    if(ioctl(fd, EVIOCGPHYS(sizeof(location) - 1), &location) < 1) {
//        fprintf(stderr, "could not get location for %s, %s\n", device, strerror(errno));
//        LOGE("could not get location for %s, %s\n", device, strerror(errno));
        location[0] = '\0';
    }
    if(ioctl(fd, EVIOCGUNIQ(sizeof(idstr) - 1), &idstr) < 1) {
//        fprintf(stderr, "could not get idstring for %s, %s\n", device, strerror(errno));
//        LOGE("could not get idstring for %s, %s\n", device, strerror(errno));
        idstr[0] = '\0';
    }

    if (ioctl(fd, EVIOCSCLOCKID, &clkid) != 0) {
//        fprintf(stderr, "Can't enable monotonic clock reporting: %s\n", strerror(errno));
//        LOGE("Can't enable monotonic clock reporting: %s\n", strerror(errno));
        // a non-fatal error
    }

    new_ufds = (pollfd *)realloc(ufds, sizeof(ufds[0]) * (nfds + 1));
    if(new_ufds == NULL) {
//        fprintf(stderr, "out of memory\n");
//        LOGE("out of memory\n");
        return -1;
    }
    ufds = new_ufds;
    new_device_names = (char **)realloc(device_names, sizeof(device_names[0]) * (nfds + 1));
    if(new_device_names == NULL) {
//        fprintf(stderr, "out of memory\n");
//        LOGE("out of memory\n");
        return -1;
    }

    new_device_disnames = (char **)realloc(device_disnames,
                                           sizeof(device_disnames[0]) * (nfds + 1));
    if(new_device_disnames == NULL) {
//        fprintf(stderr, "out of memory\n");
//        LOGE("out of memory\n");
        return -1;
    }
    device_names = new_device_names;
    device_disnames = new_device_disnames;

    if(print_flags & PRINT_DEVICE) {
//        printf("add device %d: %s\n", nfds, device);
//        LOGD("add device %d: %s\n", nfds, device);
    }
    if(print_flags & PRINT_DEVICE_INFO) {
//        printf("  bus:      %04x\n"
//               "  vendor    %04x\n"
//               "  product   %04x\n"
//               "  version   %04x\n",
//               id.bustype, id.vendor, id.product, id.version);
//        LOGD("  bus:      %04x\n"
//               "  vendor    %04x\n"
//               "  product   %04x\n"
//               "  version   %04x\n",
//               id.bustype, id.vendor, id.product, id.version);
    }
    if(print_flags & PRINT_DEVICE_NAME) {
//        printf("  name:     \"%s\"\n", name);
//        LOGD("  name:     \"%s\"\n", name);
    }
    if(print_flags & PRINT_DEVICE_INFO) {
//        printf("  location: \"%s\"\n"
//               "  id:       \"%s\"\n", location, idstr);
//        LOGD("  location: \"%s\"\n"
//               "  id:       \"%s\"\n", location, idstr);
    }
    if(print_flags & PRINT_VERSION) {
//        printf("  version:  %d.%d.%d\n",
//               version >> 16, (version >> 8) & 0xff, version & 0xff);
//        LOGD("  version:  %d.%d.%d\n",
//               version >> 16, (version >> 8) & 0xff, version & 0xff);
    }

    if (print_flags & PRINT_POSSIBLE_EVENTS && max_w == 0 && max_h == 0) {
        print_possible_events(fd, print_flags);
        if (max_w && max_h && input_dev_path == NULL) {
            //input_dev_path = new char[strlen(device)];
            input_dev_path = (char*)malloc(sizeof(char) * strlen(device));
            memset(input_dev_path, 0, strlen(device));
            strcpy(input_dev_path, device);

        }
    }

    ufds[nfds].fd = fd;
    ufds[nfds].events = POLLIN;
    device_names[nfds] = strdup(device);
    device_disnames[nfds] = strdup(name);
    nfds++;

    return 0;
}

int close_device(const char *device, int print_flags)
{
    int i;
    for(i = 1; i < nfds; i++) {
        if(strcmp(device_names[i], device) == 0) {
            int count = nfds - i - 1;
            if(print_flags & PRINT_DEVICE) {
//                printf("remove device %d: %s\n", i, device);
//                LOGD("remove device %d: %s\n", i, device);
            }
            free(device_names[i]);
            memmove(device_names + i, device_names + i + 1, sizeof(device_names[0]) * count);
            memmove(ufds + i, ufds + i + 1, sizeof(ufds[0]) * count);
            nfds--;
            return 0;
        }
    }
    if(print_flags & PRINT_DEVICE_ERRORS) {
//        fprintf(stderr, "remote device: %s not found\n", device);
//        LOGE("remote device: %s not found\n", device);
    }
    return -1;
}

static int read_notify(const char *dirname, int nfd, int print_flags)
{
    int res;
    char devname[PATH_MAX];
    char *filename;
    char event_buf[512];
    int event_size;
    int event_pos = 0;
    struct inotify_event *event;

    res = read(nfd, event_buf, sizeof(event_buf));
    if(res < (int)sizeof(*event)) {
        if(errno == EINTR) {
            return 0;
        }
//        fprintf(stderr, "could not get event, %s\n", strerror(errno));
//        LOGE("could not get event, %s\n", strerror(errno));
        return 1;
    }
    //printf("got %d bytes of event information\n", res);

    strcpy(devname, dirname);
    filename = devname + strlen(devname);
    *filename++ = '/';

    while(res >= (int)sizeof(*event)) {
        event = (struct inotify_event *)(event_buf + event_pos);
        //printf("%d: %08x \"%s\"\n", event->wd, event->mask, event->len ? event->name : "");
        if(event->len) {
            strcpy(filename, event->name);
            if(event->mask & IN_CREATE) {
                open_device(devname, print_flags);
            }
            else {
                close_device(devname, print_flags);
            }
        }
        event_size = sizeof(*event) + event->len;
        res -= event_size;
        event_pos += event_size;
    }
    return 0;
}

static int scan_dir(const char *dirname, int print_flags)
{
    char devname[PATH_MAX];
    char *filename;
    DIR *dir;
    struct dirent *de;
    dir = opendir(dirname);
    if(dir == NULL)
        return -1;
    strcpy(devname, dirname);
    filename = devname + strlen(devname);
    *filename++ = '/';
    while((de = readdir(dir))) {
        if(de->d_name[0] == '.' &&
           (de->d_name[1] == '\0' ||
            (de->d_name[1] == '.' && de->d_name[2] == '\0')))
            continue;
        strcpy(filename, de->d_name);
        open_device(devname, print_flags);
    }
    closedir(dir);
    return 0;
}

/**************************************************************************/
//TODO 优化性能
void write_record(RecordEvent it) {
    if (recordFile == NULL)
        return;
//    LOGD("writeRecord  %ld %d %d %d", it.type, it.value, it.code, it.timestamp);
    if (it.type == 0 && it.code == 0 && it.value == 0) {
        int x = -1, y = -1;
        //计算延时
        if (current_timestamp != 0) {
            long sleep_time = it.timestamp - current_timestamp;
            fprintf(recordFile, "mSleep(%d)\n", (int) sleep_time);
            //LOG("mSleep(%d)\n",(int)sleep_time);
        }
        for (RecordEvent item : keys) {
            //					System.out.println(item);
            if (item.type == 3 && item.code == 53 && item.type == 3) { // x
                pre_x = x = item.value;
            }
            if (item.type == 3 && item.code == 54 && item.type == 3) { // y
                pre_y = y = item.value;
            }
            // EV_KEY       BTN_TOUCH            DOWN
            if (item.type == 1 && item.code == 330 && item.value == 1) {// 写touchDown
                is_move = true;
                is_down = true;
                //EV_ABS       ABS_MT_TRACKING_ID   000000aa
            } else if (item.type == 3 && item.code == 57 && item.value > 0) { // 写touchDown
                is_move = true;
                is_down = true;
                //EV_KEY  BTN_TOUCH   UP    0001 014a 00000000
            } else if (item.type == 1 && item.code == 330 && item.value == 0) {// 写touchUP
                is_move = false;
                is_down = false;
                //EV_ABS       ABS_MT_TRACKING_ID   ffffffff
            } else if (item.type == 3 && item.code == 57 && item.value == -1) {// 写touchUp
                is_move = false;
                is_down = false;
            }
        }
        if (x == -1 && y != -1) {
            x = pre_x;
        } else if (x != -1 && y == -1) {
            y = pre_y;
        }
//        TSPoint point = {x, y};
//        TSPoint p = TSLuaOper::shard()->convertPointR(point, orient);
//        x = p.x;
//        y = p.y;
        if (is_move && is_down) { // down
            fprintf(recordFile, "touchDown(%d,%d)\n", x, y);
            is_down = false;
        } else if (is_move) {// 写入 touchDown
            if (x != -1 && y != -1) {
                fprintf(recordFile, "touchMove(%d,%d)\n", x, y);
            }
        } else if (is_move == false && is_down == false && pre_x != -1 && pre_y != -1) {
//            TSPoint point = {preX, preY};
//            TSPoint p = TSLuaOper::shard()->convertPointR(point, orient);
            fprintf(recordFile, "touchUp(%d,%d)\n", pre_x, pre_y);
        }
        current_timestamp = it.timestamp;
        keys.clear();
    } else {
        keys.push_back(it);
    }
}

void* getevent_main(void *args){
    int c;
    int i;
    int res;
    int get_time = 0;
    int print_device = 0;
    char *newline = "\n";
    uint16_t get_switch = 0;
    struct input_event event;
    int print_flags = 0;
    int print_flags_set = 0;
    int dont_block = -1;
    int event_count = 0;
    int sync_rate = 0;
    int64_t last_sync_time = 0;
    const char *device = NULL;
    const char *device_path = "/dev/input";

    LOGD("getevent_main begin");
    //打开设备的读权限
    FILE *pp = popen("su root", "w"); //建立管道
    if (!pp) {
        return NULL;
    }
    fputs("chmod 666 /dev/input/*\n", pp);
    pclose(pp); //关闭管道
    print_flags = PRINT_DEVICE_ERRORS | PRINT_DEVICE | PRINT_DEVICE_NAME
                  | PRINT_POSSIBLE_EVENTS;
    print_flags_set = 1;

    nfds = 1;
    ufds = (pollfd *) calloc(1, sizeof(ufds[0]));
    ufds[0].fd = inotify_init();
    ufds[0].events = POLLIN;
    if(device) {
        if(!print_flags_set)
            print_flags |= PRINT_DEVICE_ERRORS;
        res = open_device(device, print_flags);
        if(res < 0) {
            return NULL;
        }
    } else {
        if(!print_flags_set)
            print_flags |= PRINT_DEVICE_ERRORS | PRINT_DEVICE | PRINT_DEVICE_NAME;
        print_device = 1;
        res = inotify_add_watch(ufds[0].fd, device_path, IN_DELETE | IN_CREATE);
        if(res < 0) {
//            fprintf(stderr, "could not add watch for %s, %s\n", device_path, strerror(errno));
            LOGE("could not add watch for %s, %s\n", device_path, strerror(errno));
            return NULL;
        }
        res = scan_dir(device_path, print_flags);
        if(res < 0) {
//            fprintf(stderr, "scan dir failed for %s\n", device_path);
            LOGE("scan dir failed for %s\n", device_path);
            return NULL;
        }
    }

    struct timeval tv;
    gettimeofday(&tv, NULL);
    //初始化时间戳
    current_timestamp = (tv.tv_sec % (12 * 3600) * 1000 + tv.tv_usec / 1000);
    //清空记录
    keys.clear();

    while(1) {
        //int pollres =
        poll(ufds, nfds, -1);
        //printf("poll %d, returned %d\n", nfds, pollres);
        if(ufds[0].revents & POLLIN) {
            read_notify(device_path, ufds[0].fd, print_flags);
        }
        for(i = 1; i < nfds; i++) {
            if(ufds[i].revents) {
                if(ufds[i].revents & POLLIN) {
                    res = read(ufds[i].fd, &event, sizeof(event));
                    if(res < (int)sizeof(event)) {
//                        fprintf(stderr, "could not get event\n");
//                        LOGE("could not get event\n");
                        return NULL;
                    }

                    // 录制模块
                    if (strstr(device_names[i], input_dev_path) && tbot::Control::shared()->get_recording()) {
//                        LOGD("%04d %04d %04d", event.type, event.code, event.value);
                        bool record_it = false;
                        if (event.type == 3 && event.code == 47) {
                            record_it = true;
                        } else if (event.type == 3 && event.code == 57) {
                            record_it = true;
                        } else if (event.type == 3 && event.code == 53) {  // x
                            record_it = true;
                        } else if (event.type == 3 && event.code == 54) { // y
                            record_it = true;
                        } else if (event.type == 0 && event.code == 0 && event.value == 0) {
                            record_it = true;
                        } else if (event.type == 1 && event.code == 330 &&
                                   (event.value == 1 || event.value == 0)) {// DOWN 和 UP
                            record_it = true;
                        }
                        if (record_it) {
                            //tv.tv_sec 秒  , tv.tv_usec 纳秒
                            gettimeofday(&tv, NULL);
                            RecordEvent point = {event.type, event.code,
                                                 event.code == 53 ? event.value * wm_w / max_w : (
                                                         event.code == 54 ? event.value * wm_h /  max_h
                                                                          : event.value),
                                                 tv.tv_sec % (12 * 3600) * 1000 +
                                                 tv.tv_usec / 1000};
                            write_record(point);
                        }
                    }
                    //监听音量键
                    if (event.type == 1 && event.code == 115 && event.value == 0) {
                            //localSocketSend(KEY_VOLUMEUP, "");
                            LOGD("KEY_VOLUMEUP: %d", getpid());
                            tbot::Message* msg = new tbot::Message(KEY_VOLUMEUP, "");
                            msg->flag = tbot::Control::shared()->get_recording() ? 1 : tbot::Control::shared()->get_running() ? 2 :0;
                            tbot::local_client_send(msg->toJson().c_str());
                            delete(msg);
                    } else if (event.type == 1 && event.code == 114 && event.value == 0) {
                            LOGD("KEY_VOLUMEDOWN: %d", getpid());
                            tbot::Message* msg = new tbot::Message(KEY_VOLUMEDOWN, "");
                            msg->flag = tbot::Control::shared()->get_recording() ? 1 : tbot::Control::shared()->get_running() ? 2 :0;
                            tbot::local_client_send(msg->toJson().c_str());
                            delete(msg);
                    }

                    if(event_count && --event_count == 0)
                        return 0;
                }
            }
        }
    }

    LOGD("结束录制");
    pthread_detach(pthread_self());
    pthread_exit(NULL);
    return 0;
}
