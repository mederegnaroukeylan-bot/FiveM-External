#pragma once
#include <Windows.h>
#include <d3d11.h>
#include "../ext/ImGui 1.90/imgui.h"

namespace Overlay {
    bool InitOverlay(HINSTANCE hInstance);
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    HWND GetHWND();
    ImDrawList* GetDrawList();
}
