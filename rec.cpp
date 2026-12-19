// /rec [seconds] - reconnect to the current server. SA-MP 0.3.DL only.
// Addresses from BlastHackNet/SAMP-API
#include <windows.h>
#include <stdlib.h>
#include <string.h>

static DWORD g_samp;

enum : DWORD {
    REF_NETGAME = 0x2ACA24, REF_INPUT = 0x2ACA14,
    FN_SETSTATE = 0x81F0, FN_SHUTDOWN_FOR_RESTART = 0xA230, FN_ADDCOMMAND = 0x691B0,
    OFF_RAKCLIENT = 0x2C, OFF_GAMESTATE = 0x3CD, OFF_LASTCONNECT = 0x3D1,
};
static const BYTE kSetStateBytes[] = {0x8B, 0x44, 0x24, 0x04, 0x89, 0x81, 0xCD, 0x03, 0x00, 0x00, 0xC2, 0x04, 0x00};

typedef void(__cdecl* CMDPROC)(const char*);
typedef void(__thiscall* SetState_t)(void*, int);
typedef void(__thiscall* Shutdown_t)(void*);
typedef void(__thiscall* AddCommand_t)(void*, const char*, CMDPROC);
typedef void(__thiscall* Disconnect_t)(void*, unsigned int, unsigned char);

static void __cdecl CmdRec(const char* params) {
    BYTE* net = *(BYTE**)(g_samp + REF_NETGAME);
    if (!net) return;
    int secs = (params && *params) ? atoi(params) : 0;
    if (secs < 0) secs = 0;

    void* rak = *(void**)(net + OFF_RAKCLIENT);
    if (rak && *(int*)(net + OFF_GAMESTATE) == 5 /* connected */) {
        ((Disconnect_t)(*(void***)rak)[2])(rak, 500, 0);
        ((Shutdown_t)(g_samp + FN_SHUTDOWN_FOR_RESTART))(net);
    }
    ((SetState_t)(g_samp + FN_SETSTATE))(net, 1 /* wait connect */);
    // CNetGame::Connect fires once 3000 ms have passed since the last attempt.
    *(DWORD*)(net + OFF_LASTCONNECT) = GetTickCount() - 3000 + (DWORD)secs * 1000;
}

static DWORD WINAPI Init(LPVOID) {
    while (!(g_samp = (DWORD)GetModuleHandleA("samp.dll"))) Sleep(100);
    if (memcmp((void*)(g_samp + FN_SETSTATE), kSetStateBytes, sizeof kSetStateBytes) != 0) {
        MessageBoxA(NULL, "rec.asi: samp.dll is not 0.3.DL-R1, /rec disabled.", "rec.asi", MB_ICONWARNING);
        return 0;
    }
    void* input;
    while (!(input = *(void**)(g_samp + REF_INPUT)) || !*(void**)(g_samp + REF_NETGAME)) Sleep(100);
    ((AddCommand_t)(g_samp + FN_ADDCOMMAND))(input, "rec", CmdRec);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(h);
        CloseHandle(CreateThread(NULL, 0, Init, NULL, 0, NULL));
    }
    return TRUE;
}
