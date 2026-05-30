//
// Created by Developer on 2020-02-22.
//

#ifndef TOUCHBOT_TOUCH_INPUT_H
#define TOUCHBOT_TOUCH_INPUT_H


namespace tbot {

    class TouchInput {
    public:

        static void touchInputDown(int fd, int id, int x, int y);
        static void touchInputUp(int fd, int id, int x, int y);
        static void touchInputMove(int fd, int id, int x, int y);

    };

}
#endif //TOUCHBOT_TOUCH_INPUT_H
