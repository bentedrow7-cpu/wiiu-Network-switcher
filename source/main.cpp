#include <whb/proc.h>
#include <whb/log.h>
#include <whb/log_console.h>
#include <vpad/input.h>
#include <sysapp/launch.h>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

const std::string activeDir = "fs:/vol/external01/wiiu/environments/aroma/plugins/";
const std::string targetPlugin = activeDir + "network_active.wps";
const std::string stateFile = "fs:/vol/external01/wiiu/network-profiles/current_network.txt";

std::string getCurrentNetwork() {
    if (!fs::exists(targetPlugin)) {
        return "Nintendo Network (Default)";
    }
    if (fs::exists(stateFile)) {
        std::ifstream file(stateFile);
        std::string savedName;
        if (std::getline(file, savedName) && !savedName.empty()) {
            return savedName;
        }
    }
    return "Custom / Third-Party Network";
}

void switchNetwork(const std::string& networkName, const std::string& sourcePlugin) {
    WHBLogPrintf("Switching to %s...", networkName.c_str());
    WHBLogConsoleDraw();

    try {
        fs::create_directories("fs:/vol/external01/wiiu/network-profiles/");

        // Remove any existing active network plugin
        if (fs::exists(targetPlugin)) {
            fs::remove(targetPlugin);
        }

        // Copy the chosen network plugin into Aroma's active plugins folder
        if (!sourcePlugin.empty()) {
            if (!fs::exists(sourcePlugin)) {
                WHBLogPrintf("Error: Missing plugin file at %s", sourcePlugin.c_str());
                WHBLogConsoleDraw();
                return;
            }
            fs::copy_file(sourcePlugin, targetPlugin, fs::copy_options::overwrite_existing);
        }

        // Save the active network name so the app remembers next time
        std::ofstream out(stateFile);
        out << networkName;
        out.close();

        WHBLogPrintf("Done! Rebooting Wii U...");
        WHBLogConsoleDraw();

        SYSLaunchMenu();
    } catch (const std::exception& e) {
        WHBLogPrintf("Error: %s", e.what());
        WHBLogConsoleDraw();
    }
}

int main(int argc, char** argv) {
    WHBProcInit();
    WHBLogConsoleInit();

    WHBLogPrintf("====================================");
    WHBLogPrintf("      Wii U Network Switcher        ");
    WHBLogPrintf("====================================");
    WHBLogPrintf("Current: %s", getCurrentNetwork().c_str());
    WHBLogPrintf("------------------------------------");
    WHBLogPrintf("Press A: Nintendo Network");
    WHBLogPrintf("Press X: Pretendo Network");
    WHBLogPrintf("Press B: Samtendo Network");
    WHBLogPrintf("Press Y: Custom Network");
    WHBLogPrintf("Press HOME: Exit");
    WHBLogConsoleDraw();

    VPADStatus status;
    VPADReadError error;

    while (WHBProcIsRunning()) {
        VPADRead(VPAD_CHAN_0, &status, 1, &error);

        if (error == VPAD_READ_SUCCESS) {
            if (status.trigger & VPAD_BUTTON_A) {
                switchNetwork("Nintendo Network", "");
            } else if (status.trigger & VPAD_BUTTON_X) {
                switchNetwork("Pretendo Network", "fs:/vol/external01/wiiu/network-profiles/pretendo/inkay.wps");
            } else if (status.trigger & VPAD_BUTTON_B) {
                switchNetwork("Samtendo Network", "fs:/vol/external01/wiiu/network-profiles/samtendo/electrode.wps");
            } else if (status.trigger & VPAD_BUTTON_Y) {
                switchNetwork("Custom Network", "fs:/vol/external01/wiiu/network-profiles/custom/custom.wps");
            }
        }
    }

    WHBLogConsoleFree();
    WHBProcShutdown();
    return 0;
}
