#include <vpad/input.h>
#include <whb/proc.h>
#include <whb/log.h>
#include <whb/log_console.h>
#include <coreinit/thread.h>
#include <coreinit/time.h>

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    WHBProcInit();
    WHBLogConsoleInit();

    WHBLogPrint("================================");
    WHBLogPrint("       NETWORK SWITCHER");
    WHBLogPrint("================================");
    WHBLogPrint("A - Nintendo Network");
    WHBLogPrint("X - Pretendo");
    WHBLogPrint("B - Samtendo");
    WHBLogPrint("Y - Custom Network");
    WHBLogPrint("HOME - Exit");
    WHBLogPrint("--------------------------------");
    WHBLogPrint("Waiting for GamePad input...");

    VPADStatus status = {};
    VPADReadError error;

    while (WHBProcIsRunning()) {
        VPADRead(VPAD_CHAN_0, &status, 1, &error);

        if (error == VPAD_READ_SUCCESS) {
            if (status.trigger & VPAD_BUTTON_A) {
                WHBLogPrint("Nintendo Network selected");
            }
            else if (status.trigger & VPAD_BUTTON_X) {
                WHBLogPrint("Pretendo selected");
            }
            else if (status.trigger & VPAD_BUTTON_B) {
                WHBLogPrint("Samtendo selected");
            }
            else if (status.trigger & VPAD_BUTTON_Y) {
                WHBLogPrint("Custom Network selected");
            }
        }

        WHBLogConsoleDraw();
        OSSleepTicks(OSMillisecondsToTicks(16));
    }

    WHBLogConsoleFree();
    WHBProcShutdown();

    return 0;
}
