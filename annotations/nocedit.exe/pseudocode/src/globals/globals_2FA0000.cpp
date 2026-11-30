#include "nocturne.h"

// =============================================================================
// GLOBAL VARIABLE DEFINITIONS - Range 0x2FA0000
// =============================================================================

// UNetPacket
UNetPacket g_NetworkReceivePacket = {};

// char*[1024]
char* g_MessageKeys[1024] = {};
char* g_MessageTexts[1024] = {};

// char[1024][128]
char g_MessageKeyStorage[1024][128] = {};

// int
int g_UseOSFonts = {};
int g_LocalizationLoaded = {};
int g_LocalizedStringCount = {};

