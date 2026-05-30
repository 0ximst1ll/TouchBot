//
// Created by Developer on 2020-03-02.
//

#ifndef TOUCHBOT_STATIC_TOOL_H
#define TOUCHBOT_STATIC_TOOL_H
#include <string>

using std::string;

namespace tbot {

    class StaticTool {
    public:
        static void toast(const char* content, int time);
        static void runApp(const char* content);
        static void dialog(const char* content);

    };
}


#endif //TOUCHBOT_STATIC_TOOL_H
