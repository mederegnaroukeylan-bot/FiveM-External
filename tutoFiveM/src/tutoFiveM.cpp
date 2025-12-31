#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <vector>
#include "strucs.h"
#include "mem.h"
#include "Overlay.h"



    
enum boneIdex {
    RIGHT_FOOT = 1,   // Pied droit
    LEFT_FOOT = 2,   // Pied gauche
    RIGHT_ARM = 5,  //Bras droit
    LEFT_ARM = 6,  //Bras gauche
    NECK = 7,     //Coup
    BASSIN = 8,  //Bassin
    HEAD = 0    //Tete
};

std::vector<std::pair<int, int>> boneConnections{
    { HEAD, NECK },
    { NECK, BASSIN },
    { NECK, RIGHT_ARM },
    { NECK, LEFT_ARM },
    { BASSIN, LEFT_FOOT },
    { BASSIN, RIGHT_FOOT }
};

    int main() {

        const std::wstring proc = L"FiveM_GTAProcess.exe";
        DWORD pid = getPid(proc);
        uintptr_t base = attach(pid, proc);

        if (Overlay::InitOverlay(GetModuleHandle(nullptr))) {
            std::cerr << "<-> Échec de l'initialisation de l'overlay\n";
            return -1;
        }

        uintptr_t world = mem::read<uintptr_t>(base + 0x25B14B0);
        uintptr_t viewport = mem::read <uintptr_t>(base + 0x201DBA0);
        uintptr_t localplayer = mem::read <uintptr_t>(world + 0x8);
        uintptr_t replay = mem::read<uintptr_t>(base + 0x1FBD4F0);
        uintptr_t pedReplaceInterface = mem::read<uintptr_t>(replay + 0x18);

        while (true) {

            Matrix viewMatrix = mem::read<Matrix>(viewport + 0x24C);

            Overlay::BeginFrame();
            ImDrawList* draw = Overlay::GetDrawList();

            uintptr_t pedList = mem::read<uintptr_t>(pedReplaceInterface + 0x100);
            if (!pedList) return -1;

            for (int i = 1; i < 1500; i++) {
                uintptr_t ped = mem::read<uintptr_t>(pedList + (i * 0x10));

                Matrix boneMatrix = mem::read<Matrix>(ped + 0x60);

                if (!ped || ped < 0xFFFFFF) continue;

                for (auto& connection : boneConnections) {
                    int a = connection.first;
                    int b = connection.second;
                    Vec3 posA = mem::read<Vec3>(ped + (0x410 + 0x10 * a)).Transform(&boneMatrix);
                    Vec3 posB = mem::read<Vec3>(ped + (0x410 + 0x10 * b)).Transform(&boneMatrix);
                
                    Vec2 screenA, screenB;
                    if (!posA.world_to_screen(viewMatrix, screenA) || !posB.world_to_screen(viewMatrix, screenB)) continue;
                
                    draw->AddLine(ImVec2(screenA.x, screenA.y), ImVec2(screenB.x, screenB.y), IM_COL32(255, 255, 255, 255), 1.5f);
            }
           
        }



        /* ARME CHEAT FIVE M
        uintptr_t world = 0;
        uintptr_t  localplayer = 0;
        uintptr_t  wm = 0;
        uintptr_t info = 0;

        if (!ReadProcessMemory(hProc, (LPCVOID)(base + 0x25B14B0), &world, sizeof(world), nullptr)) {
            std::cerr << "<-> Erreur de lecture de world\n";
            return -1;
        }
        if (!ReadProcessMemory(hProc, (LPCVOID)(world + 0x8), &localplayer, sizeof(localplayer), nullptr)) {
            std::cerr << "<-> Erreur de lecture de localplayer\n";
            return -1;
        }
        if (!ReadProcessMemory(hProc, (LPCVOID)(localplayer + 0x10B8), &wm, sizeof(wm), nullptr)) {
            std::cerr << "<-> Erreur de lecture de WM\n";
            return -1;
        }
        if (!ReadProcessMemory(hProc, (LPCVOID)(wm + 0x20), &info, sizeof(info), nullptr)) {
            std::cerr << "<-> Erreur de lecture de info\n";
            return -1;
        }


        float reload = 999.f;
        float spread = 0.f;
        float range = 9999.f;
        float recoil = 0.01f;

        WriteProcessMemory(hProc, (LPVOID)(info + 0x134), &reload, sizeof(reload), nullptr);
        WriteProcessMemory(hProc, (LPVOID)(info + 0x74), &spread, sizeof(spread), nullptr);
        WriteProcessMemory(hProc, (LPVOID)(info + 0x28C), &range, sizeof(range), nullptr);
        WriteProcessMemory(hProc, (LPVOID)(info + 0x2F4), &recoil, sizeof(recoil), nullptr);
        */

        /* NOCLIP FIVEM FREEZ A AMELIORER
        bool noclip = false;
        uint8_t freezestate = 0;

        uintptr_t cam = 0;
        uintptr_t navigation = 0;

        if (!ReadProcessMemory(hProc, (LPCVOID)(base + 0x201E7D0), &cam, sizeof(cam), nullptr)) {
            std::cerr << "<-> Erreur de lecture de la cam\n";
            return -1;
        }
        if (!ReadProcessMemory(hProc, (LPCVOID)(localplayer + 0x30), &navigation, sizeof(navigation), nullptr)) {
            std::cerr << "<-> Erreur de lecture de navigation\n";
            return -1;
        }

        while (true) {
            if (GetAsyncKeyState('m') & 1) {
                noclip = !noclip;

                if (noclip) {
                    freezestate = 3;
                    WriteProcessMemory(hProc, (LPVOID)(localplayer + 0x2E), &freezestate, sizeof(freezestate), nullptr);
                }
            }
            else {
                freezestate = 3;
                WriteProcessMemory(hProc, (LPVOID)(localplayer + 0x2E), &freezestate, sizeof(freezestate), nullptr);
            }
            if (noclip) {
                Vec3 lPos = {};
                ReadProcessMemory(hProc, (LPCVOID)(localplayer + 0X90), &lPos, sizeof(lPos), nullptr);

                Vec3 forward = {};
                ReadProcessMemory(hProc, (LPCVOID)(cam + 0x3D0), &forward, sizeof(forward), nullptr);

                Vec3 right = { -forward.y, forward.x, 0 };

                if (GetAsyncKeyState('Z') & 0x8000) lPos = lPos + forward * 1;
                if (GetAsyncKeyState('S') & 0x8000) lPos = lPos - forward * 1;
                if (GetAsyncKeyState('Q') & 0x8000) lPos = lPos + right * 1;
                if (GetAsyncKeyState('D') & 0x8000) lPos = lPos - right * 1;
                if (GetAsyncKeyState(VK_LCONTROL) & 0x8000) lPos.z -= 1;
                if (GetAsyncKeyState(VK_SPACE) & 0x8000) lPos.z += 1;

                WriteProcessMemory(hProc, (LPVOID)(localplayer + 0x90), &lPos, sizeof(lPos), nullptr);
                WriteProcessMemory(hProc, (LPVOID)(navigation + 0x30), &lPos, sizeof(lPos), nullptr);
                WriteProcessMemory(hProc, (LPVOID)(navigation + 0x2E), &lPos, sizeof(lPos), nullptr);
            }
            */

        while (true) {

            Overlay::EndFrame();

            Sleep(3);
        }

        std::cout << "Hello World!\n";

        // if (GetAsyncKeyState(VK_ESCAPE) & 1)
           //  break;
    }
     CloseHandle(hProc);
      return 0;
  }





