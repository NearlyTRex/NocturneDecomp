// =============================================================================
// SETTINGS IN NOCTURNE.INI — implementation
// =============================================================================
//
// See ini_setting.h for why every read checks the file first.

#include "core/ini_setting.h"

#include "nocturne.h"
#include "watcom/path.h"

#include <cstdio>
#include <string>

// The engine's INI accessors take char* rather than const char*.
static char s_ini_path[] = NOCTURNE_INI_PATH;

extern "C" int nocturne_ini_exists(void) {
    std::string resolved = watcom_resolve_fs_path(s_ini_path);
    FILE *probe = fopen(resolved.c_str(), "rb");

    if (probe == nullptr) {
        return 0;
    }
    fclose(probe);
    return 1;
}

// The installer default settings.
// clang-format off
static const char kInstallerSettings[] =
    "; Nocturne settings\r\n"
    "\r\n"
    "[Graphics]\r\n"
    "gamePIXX=640\r\n"
    "gamePIXY=480\r\n"
    "gameBPP=32\r\n"
    "useDirect3D=0\r\n"
    "useAGPFlag=2\r\n"
    "rendererDLLPath=tridx6.dll\r\n"
    "gamma=65536\r\n"
    "heroNumber=2\r\n"
    "haloMode=0\r\n"
    "firstTimeFlag=1\r\n"
    "\r\n"
    "[Sound]\r\n"
    "HwMixingEnabled=0\r\n"
    "SfxChannel2Vol=1\r\n"
    "SfxChannel2Enabled=1\r\n"
    "SfxChannel1Vol=0.6\r\n"
    "SfxChannel1Enabled=1\r\n"
    "SfxChannel0Vol=0.6\r\n"
    "SfxChannel0Enabled=1\r\n"
    "Mute=0\r\n"
    "Hz=22050\r\n"
    "Channels=2\r\n"
    "Bits=16\r\n"
    "DeviceName=\r\n"
    "\r\n"
    "\r\n"
    "[Control]\r\n"
    "keyWalk=328\r\n"
    "keyBackup=336\r\n"
    "keyRun=42\r\n"
    "keyRight=333\r\n"
    "keyLeft=331\r\n"
    "keyFire=57\r\n"
    "keyPickup=28\r\n"
    "keyLight=33\r\n"
    "keyDraw=32\r\n"
    "keyPointUp=16\r\n"
    "keyPointDown=30\r\n"
    "keyWeapon1=2\r\n"
    "keyWeapon2=3\r\n"
    "keyWeapon3=4\r\n"
    "keyWeapon4=5\r\n"
    "keyWeapon5=6\r\n"
    "gameControl=0\r\n"
    "xCenter=0\r\n"
    "yCenter=32768\r\n"
    "xStickMin=256\r\n"
    "xStickMax=65280\r\n"
    "yStickMin=256\r\n"
    "yStickMax=65280\r\n"
    "keyStrafe=56\r\n"
    "keyStrafeLeft=44\r\n"
    "keyStrafeRight=45\r\n"
    "keyInventory=15\r\n"
    "invertMouseYAxis=0\r\n"
    "alwaysRun=0\r\n"
    "xMouseSensitivity=65536\r\n"
    "yMouseSensitivity=65536\r\n"
    "aimMode=0\r\n"
    "keyJump=34\r\n"
    "keyUseItem=28\r\n"
    "keyNextWeapon=13\r\n"
    "keyPrevWeapon=12\r\n"
    "keyNextItem=26\r\n"
    "keyPrevItem=27\r\n"
    "keyItemDesc=53\r\n"
    "keyNextAmmo=41\r\n"
    "keyInfrared=23\r\n"
    "autoUseHealth=1\r\n"
    "\r\n"
    "[Debug]\r\n"
    "logConsoleFlag=0\r\n"
    "headOfHorrorCheat=0\r\n"
    "\r\n"
    "\x1a";
// clang-format on

extern "C" void nocturne_ini_create(void) {
    if (nocturne_ini_exists() != 0) {
        return;
    }
    FILE *created = fopen(watcom_resolve_fs_path(s_ini_path, WatcomPathUse::Write).c_str(), "wb");
    if (created != nullptr) {
        fwrite(kInstallerSettings, 1, sizeof(kInstallerSettings) - 1, created);
        fclose(created);
    }
}

extern "C" int nocturne_ini_get_int(const char *section, const char *key, int fallback) {
    if (nocturne_ini_exists() == 0) {
        return fallback;
    }
    return engine_ini_cpp_getProfileInteger_FUN_004fb9a0((char *)section, (char *)key, fallback,
                                                         s_ini_path);
}

extern "C" int nocturne_ini_cycle(int value, int step, int count) {
    int next = (value + step) % count;

    return (next < 0) ? next + count : next;
}

extern "C" void nocturne_ini_set_int(const char *section, const char *key, int value) {
    char text[16];

    snprintf(text, sizeof(text), "%d", value);
    engine_ini_cpp_writeProfileString_FUN_004fba40((char *)section, (char *)key, text, s_ini_path);
}
