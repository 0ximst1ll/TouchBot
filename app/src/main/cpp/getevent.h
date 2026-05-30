//
// Created by Developer on 2020-02-25.
//

#ifndef TOUCHBOT_GETEVENT_H
#define TOUCHBOT_GETEVENT_H

//操作记录
struct RecordEvent {
public:
    int type;
    int code;
    int value;
    long timestamp;
};

void* getevent_main(void *args);

#endif //TOUCHBOT_GETEVENT_H
