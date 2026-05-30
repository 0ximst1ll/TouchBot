package com.lxyxlx.touchbot;

import android.os.SystemClock;
import android.util.Log;
import android.view.MotionEvent;

public class Injector {

    private static class PointerInfo {
        public float curX;
        public float curY;
        public int inputID;
        public boolean isIdle;

        private PointerInfo() {
        }
    }

    private static PointerInfo[] pointerInfoArray = null;



    private static int getPointerNumber() {
        int num = 0;
        for (int i = 0; i < 5; i++) {
            if (!pointerInfoArray[i].isIdle) {
                num++;
            }
        }
        return num;
    }

    private static int getUnidleNumUntilPointerId(int pointerId) {
        int UnidleNum = 0;
        for (int i = 0; i < pointerId; i++) {
            if (!pointerInfoArray[i].isIdle) {
                UnidleNum++;
            }
        }
        return UnidleNum;
    }

    private static int findPointerIdByInputId(int inputId) {
        for (int i = 0; i < 5; i++) {
            if (!pointerInfoArray[i].isIdle && pointerInfoArray[i].inputID == inputId) {
                return i;
            }
        }
        return -1;
    }


    private static int generateAction(int inputId, int touchType) {
        int action = 0;
        int pointerNum = getPointerNumber();
        int pointerId = getUnidleNumUntilPointerId(findPointerIdByInputId(inputId));
//        switch (touchType) {
//            case 1:
//                if (1 != pointerNum) {
//                    action = (pointerId * IpcCommand.DEBUG_SCRIPT) + 5;
//                    break;
//                } else {
//                    action = 0;
//                    break;
//                }
//            case 2:
//                if (1 != pointerNum) {
//                    action = (pointerId * IpcCommand.DEBUG_SCRIPT) + 2;
//                    break;
//                } else {
//                    action = 2;
//                    break;
//                }
//            case 3:
//                if (1 != pointerNum) {
//                    action = (pointerId * IpcCommand.DEBUG_SCRIPT) + 6;
//                    break;
//                } else {
//                    action = 1;
//                    break;
//                }
//        }
        Log.e("injector", "injector>>>>>>touchType:" + touchType + "action:" + action + "---pointerNum:" + pointerNum + "---pointerId:" + pointerId);
        return action;
    }



    private static PointerInfo findPointerInfoItemByInputId(int inputId) {
        for (int i = 0; i < 5; i++) {
            if (!pointerInfoArray[i].isIdle && pointerInfoArray[i].inputID == inputId) {
                return pointerInfoArray[i];
            }
        }
        return null;
    }


//    public static void TouchUp(int id) {
//        if (pointerInfoArray != null && findPointerInfoItemByInputId(id) != null) {
//            long now = SystemClock.uptimeMillis();
//            int action = generateAction(id, 3);
//            int pointerNum = getPointerNumber();
//            generatePointerMotionArray();
//            getInstrument().sendPointerSync(MotionEvent.obtain(now, now, action, pointerNum, pointerPropArray, pointerCoords, 0, 0, 0.0f, 0.0f, 0, 0, 0, 0));
//            releasePointerInfoArrayItem(id);
//        }
//    }
}
