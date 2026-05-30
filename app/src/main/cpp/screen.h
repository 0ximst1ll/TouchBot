//
// Created by Developer on 2020-03-01.
//

#ifndef TOUCHBOT_SCREEN_H
#define TOUCHBOT_SCREEN_H

namespace tbot{
    class Screen{
    public:
        static void init();

        static int getColor(int x, int y);
        static bool isColor(int x, int y, int color, int accuracy);
        static bool isColor(int x, int y, int color, int accuracy, uint32_t* pixel);
        static bool cmpColor(int color1, int color2, int accuracy);
        static bool isRangeColor(int x, int y, int color, int accuracy, int x_offset, int y_offset);
        static bool findMultiColorInRegionFuzzy(int color, const char* posandcolor, int degree, int x1, int y1, int x2, int y2, int* findx, int* findy);

        static char* updateScreen();
        static int snapshot(const char* name, int x1, int y1, int x2, int y2);
        static int findImageInRegionFuzzy(const char* name, int degree, int x1, int y1, int x2, int y2, int* findx, int* findy);

        static int getHeight();
        static int getWidth();

        static int getAppHeight();
        static int getAppWidth();

    };
}

#endif //TOUCHBOT_SCREEN_H
