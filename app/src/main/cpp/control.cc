//
// Created by Developer on 2020-02-23.
//

#include <string>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/inotify.h>
#include <sys/poll.h>
#include <linux/input.h>
#include <unistd.h>
#include <dirent.h>
#include <list>

#include <logging.h>

#include "message.h"
#include "common.h"

#include "control.h"
#include "ipc.h"
#include "static_tool.h"
#include "android_impl.h"
#include "crypto_impl.h"
#include "screen.h"
#include "tbs_loader.h"

using std::string;
using std::list;

//当前的时间戳
extern int current_timestamp;
//记录的文件
extern FILE *recordFile;

char* my_input_dev_path;

int mmaxW;
int mmaxH;

void lua_line_hook(lua_State *L, lua_Debug *ar) {
    if (ar->event == LUA_HOOKLINE || tbot::Control::shared()->get_script_stop()) {
        if (tbot::Control::shared()->get_script_stop()) {
            //调用用户退出回调
            lua_getglobal(L, "beforeUserExit");
            if (lua_pcall(L, 0, 0, 0) == 0) {
            }
            LOGD("send User Exit single");
            luaL_error(L, "User Exit.");
        }
    }
}

int sleep(lua_State *L) {
    unsigned int time = (unsigned int) luaL_checkinteger(L, 1);
    //TODO
    tbot::Control::shared()->sleepWait(time);
    return 0;
}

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


static int print_possible_events(int fd, int print_flags)
{
    uint8_t *bits = NULL;
    ssize_t bits_size = 0;
    const char* label;
    int i, j, k;
    int res, res2;

    printf("  events:\n");
    for(i = EV_KEY; i <= EV_MAX; i++) { // skip EV_SYN since we cannot query its available codes
        int count = 0;
        while(1) {
            res = ioctl(fd, EVIOCGBIT(i, bits_size), bits);
            if(res < bits_size)
                break;
            bits_size = res + 16;
            bits = (uint8_t *)realloc(bits, bits_size * 2);
            if(bits == NULL) {
                fprintf(stderr, "failed to allocate buffer of size %d\n", (int)bits_size);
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
            for(k = 0; k < 8; k++)
                if(bits[j] & 1 << k) {
                    char down;
                    if(j < res2 && (bits[j + bits_size] & 1 << k))
                        down = '*';
                    else
                        down = ' ';
                    if(count == 0)
                        printf("    %s (%04x):", label, i);
                    else if((count & (print_flags & PRINT_LABELS ? 0x3 : 0x7)) == 0 || i == EV_ABS)
                        printf("\n               ");
                    value = j * 8 + k;
                    if(i == EV_ABS) {
                        struct input_absinfo abs;
                        if(ioctl(fd, EVIOCGABS(j * 8 + k), &abs) == 0) {
                            printf(" : value %d, min %d, max %d, fuzz %d, flat %d, resolution %d",
                                   abs.value, abs.minimum, abs.maximum, abs.fuzz, abs.flat,
                                   abs.resolution);
                            if (value == 0x0035) { // maxW
                                mmaxW = abs.maximum;
                            }
                            if (value == 0x0036) { // maxH
                                mmaxH = abs.maximum;
                            }
                        }
                    }
                    count++;
                }
        }
        if(count)
            printf("\n");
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
        if(print_flags & PRINT_DEVICE_ERRORS)
            fprintf(stderr, "could not open %s, %s\n", device, strerror(errno));
        return -1;
    }

    if(ioctl(fd, EVIOCGVERSION, &version)) {
        if(print_flags & PRINT_DEVICE_ERRORS)
            fprintf(stderr, "could not get driver version for %s, %s\n", device, strerror(errno));
        return -1;
    }
    if(ioctl(fd, EVIOCGID, &id)) {
        if(print_flags & PRINT_DEVICE_ERRORS)
            fprintf(stderr, "could not get driver id for %s, %s\n", device, strerror(errno));
        return -1;
    }
    name[sizeof(name) - 1] = '\0';
    location[sizeof(location) - 1] = '\0';
    idstr[sizeof(idstr) - 1] = '\0';
    if(ioctl(fd, EVIOCGNAME(sizeof(name) - 1), &name) < 1) {
        //fprintf(stderr, "could not get device name for %s, %s\n", device, strerror(errno));
        name[0] = '\0';
    }
    if(ioctl(fd, EVIOCGPHYS(sizeof(location) - 1), &location) < 1) {
        //fprintf(stderr, "could not get location for %s, %s\n", device, strerror(errno));
        location[0] = '\0';
    }
    if(ioctl(fd, EVIOCGUNIQ(sizeof(idstr) - 1), &idstr) < 1) {
        //fprintf(stderr, "could not get idstring for %s, %s\n", device, strerror(errno));
        idstr[0] = '\0';
    }

    if (ioctl(fd, EVIOCSCLOCKID, &clkid) != 0) {
        fprintf(stderr, "Can't enable monotonic clock reporting: %s\n", strerror(errno));
        // a non-fatal error
    }

    print_possible_events(fd, print_flags);
    if (mmaxW !=0 && mmaxH !=0 && my_input_dev_path == NULL) {
            //my_input_dev_path = new char[strlen(device)];
            my_input_dev_path = (char*)malloc(sizeof(char) * strlen(device));
            memset(my_input_dev_path, 0, strlen(device));
            strcpy(my_input_dev_path, device);
        }
    return 0;
}

//TODO 优化查找方式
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

namespace tbot{

    //private的static也可以直接定义因为static不属于任何类
    Control* Control::m_instance = NULL;

    // 没有加锁是线程不安全的
    Control* Control::shared(){
        if (m_instance == NULL)
        {
            m_instance = new (std::nothrow) Control;
            m_instance->running = false;
            m_instance->recording = false;
        }

        return m_instance;
    }

    Control::Control(){
        //初始化缩放
        scaled = false;
        wratio = 1.0;
        hratio = 1.0;
    }

    //TODO 测试kill进程
    Control::~Control() {
        if(m_instance){
            //关闭fd
            close(input_fd);
            delete m_instance;
            m_instance = NULL;
        }
    }

    void Control::startRecord(string path){
        struct timeval tv;
        gettimeofday(&tv, NULL);
        //初始化时间戳
        current_timestamp = (tv.tv_sec % (12 * 3600) * 1000 + tv.tv_usec / 1000);
        recordFile = fopen(path.c_str(), "w");
        recording = true;
    }

    void Control::stopRecord(){
        LOGD("停止录制");
        recording = false;
        if (recordFile) {
            fclose(recordFile);
        }
    }

    void Control::runLua(void* path){
        LOGD("lua_run_start %s ", (char *) path);

        script_set_stop = false;
        running = true;
        //local_client_send(RUN_LUA, "开始运行");
        //StaticTool::toast("开始运行", 0);
        openLua();

        //走自定义的加载
        int ret = luaL_doTBfile(_lua_state, (char*)path);
        if (ret != 0) {
            const char *msg =  lua_tostring(_lua_state, -1);
            LOGD("error_str=%s", msg);
            //local_client_send(ERROR_CODE, (char *)msg);
            StaticTool::toast(msg, 0);
            log_file((const char*)path, msg);
        }
        tbot::AndroidImpl::clearEvents();
        sleepOver();
        running= false;

        LOGD("lua _run _end");
        // 脚本停止了
        //local_client_send(STOP_LUA, STOP_LUA_STR);
        StaticTool::toast(STOP_LUA_STR, 0);

    }


    void Control::stopRun(){
        running = false;
        script_set_stop = true;
    }

    void Control::sleepOver() {
        write(m_msleep_wait_pdes[1], "exit", 4);
    }

    void Control::sleepWait(int msec) {
//	LOG("pre %d %d", m_msleep_wait_pdes[0], m_msleep_wait_pdes[1]);
        pipe(m_msleep_wait_pdes);
//	LOG("end %d %d", m_msleep_wait_pdes[0], m_msleep_wait_pdes[1]);
        //等待时间
        struct timeval timeout;
        timeout.tv_sec = msec / 1000;
        timeout.tv_usec = msec % 1000 * 1000; //单位微秒

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(m_msleep_wait_pdes[0], &readfds);

        int maxfd = 0;
        if (m_msleep_wait_pdes[0] > maxfd)
            maxfd = m_msleep_wait_pdes[0];

        int res = select(maxfd + 1, &readfds, NULL, NULL, &timeout);
        close(m_msleep_wait_pdes[0]);
        close(m_msleep_wait_pdes[1]);
    }

    void Control::setLuaPath(lua_State* L, const char* path) {
        lua_getglobal( L, "package" );
        lua_getfield( L, -1, "path" ); // get field "path" from table at top of stack (-1)
        std::string cur_path = lua_tostring( L, -1 ); // grab path string from top of stack
        cur_path.append( ";" ); // do your path magic here
        cur_path.append( path );
        lua_pop( L, 1 ); // get rid of the string on the stack we just pushed on line 5
        lua_pushstring( L, cur_path.c_str() ); // push the new one
        lua_setfield( L, -2, "path" ); // set the field "path" in table at -2 with value at top of stack
        lua_pop( L, 1 ); // get rid of package table from top of stack
    }

    int Control::openLua(){
        _lua_state = luaL_newstate();
        // 注册函数
        //TODO 封装
        lua_register(_lua_state, "touchMove", AndroidImpl::touchMove);
        lua_register(_lua_state, "touchDown", AndroidImpl::touchDown);
        lua_register(_lua_state, "touchUp", AndroidImpl::touchUp);
        lua_register(_lua_state, "touchInputMove", AndroidImpl::touchInputMove);
        lua_register(_lua_state, "touchInputDown", AndroidImpl::touchInputDown);
        lua_register(_lua_state, "touchInputUp", AndroidImpl::touchInputUp);
        lua_register(_lua_state, "tap", AndroidImpl::tap);
        lua_register(_lua_state, "inputText", AndroidImpl::inputText);
        lua_register(_lua_state, "runApp", AndroidImpl::runApp);
        lua_register(_lua_state, "switchApp", AndroidImpl::switchApp);
        lua_register(_lua_state, "closeApp", AndroidImpl::closeApp);
        lua_register(_lua_state, "appIsRunning", AndroidImpl::appIsRunning);
        lua_register(_lua_state, "mSleep", sleep);
        lua_register(_lua_state, "toast", AndroidImpl::toast);
        lua_register(_lua_state, "dialog", AndroidImpl::dialog);
        lua_register(_lua_state, "getColorRGB", AndroidImpl::getColorRGB);
        lua_register(_lua_state, "getColor", AndroidImpl::getColor);
        lua_register(_lua_state, "isColor", AndroidImpl::isColor);
        lua_register(_lua_state, "snapshot", AndroidImpl::snapshot);
        lua_register(_lua_state, "isRangeColor", AndroidImpl::isRangeColor);
        lua_register(_lua_state, "findMultiColorInRegionFuzzy", AndroidImpl::findMultiColorInRegionFuzzy);
        lua_register(_lua_state, "getScreenSize", AndroidImpl::getScreenSize);
        lua_register(_lua_state, "getDisplaySize", AndroidImpl::getDisplaySize);
        lua_register(_lua_state, "setScreenScale", AndroidImpl::setScreenScale);
        lua_register(_lua_state, "findImageInRegionFuzzy", AndroidImpl::findImageInRegionFuzzy);
        lua_register(_lua_state, "httpPostForm", AndroidImpl::httpPostForm);
        lua_register(_lua_state, "getUUID", AndroidImpl::getUUID);
        lua_register(_lua_state, "ocrText", AndroidImpl::ocrText);
        lua_register(_lua_state, "log", AndroidImpl::log);

        lua_register(_lua_state, "aesEcb128Encrypt", CryptoImpl::aesEcb128Encrypt);
        lua_register(_lua_state, "aesEcb128Decrypt", CryptoImpl::aesEcb128Decrypt);

        lua_register(_lua_state, "base64Encode", CryptoImpl::base64Encode);
        lua_register(_lua_state, "base64Decode", CryptoImpl::base64Decode);
        //进入任意函数/任意函数内一行代码/任意函数退出前/lua解释器执行count条指令
        lua_sethook(_lua_state, &lua_line_hook,
                    LUA_MASKCALL | LUA_MASKLINE | LUA_MASKRET | LUA_MASKCOUNT, 1);

        //luaL_dostring(_lua_state, "package.path = package.path .. ';?.lua'");

        luaL_openlibs(_lua_state);
        luaopen_base(_lua_state);
        luaopen_table(_lua_state);
        luaopen_string(_lua_state);
        luaopen_math(_lua_state);
        lua_settop(_lua_state, 0);

        //TODO 完善路径
        setLuaPath(_lua_state, "/sdcard/TouchBot/lua/?.lua;");
        //自定义lua加载器，用作脚本加密
        insert_tbs_searcher(_lua_state, searcher_TBLua);
        return 0;
    }

    int Control::initDev(){
        int print_flags = 0;
        int res;
        const char *device_path = "/dev/input";

        LOGD("Control initDev");
        //打开设备的读权限
//        FILE *pp = popen("su root", "w"); //建立管道
//        if (!pp) {
//            return -1;
//        }
//        LOGD("chmod 666 dev/input");
//        fputs("chmod 666 /dev/input/*\n", pp);
//        //fputs("chmod 666 /dev/graphics/*\n", pp);
//        pclose(pp); //关闭管道
//        //在这之前启动失败
        system("chmod 666 /dev/graphics/*");

        LOGD("search device path");
        print_flags = PRINT_DEVICE_ERRORS | PRINT_DEVICE | PRINT_DEVICE_NAME
                      | PRINT_POSSIBLE_EVENTS;

        res = scan_dir(device_path, print_flags);
        if(res < 0) {
            LOGD("scan dir failed for %s\n", device_path);
            return -1;
        }
        LOGD("my_input_dev_path: %s", my_input_dev_path);

        input_fd = open(my_input_dev_path, O_RDWR);
        if(input_fd < 0) {
            LOGD("could not open input %s ", strerror(errno));
        }

        //初始化屏幕分辨率
        //TODO
        Screen::init();

        return 0;
    }

    //TODO 放到Screen
    void Control::setScale(float w, float h) {
        wratio = (float)Screen::getWidth() / w;
        hratio = (float)Screen::getHeight() / h;
    }


    int Control::get_fd() {
        return input_fd;
    }

    bool Control::get_recording() {
        return recording;
    }

    bool Control::get_running() {
        return running;
    }

    bool Control::get_script_stop() {
        return script_set_stop;
    }

}