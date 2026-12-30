#pragma once
#include <mmsystem.h>
#include <winmm.h>
#include <string>
#include <fstream>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "advapi32.lib")

struct MouseTweaks {
    bool mouse_precision  = false; // aceleração ligada/desligada
    bool tracking         = true;
    bool sensi            = true;
    bool flick            = true;
    bool low_latency      = true;  // 0.5ms
    bool registros        = true;
    bool islc             = true;
    bool sensi_xy         = true;
    bool flags            = true;
    bool accessibility    = true;

    int  dpi_sensitivity  = 10;    // 1..20 (SPI_SETMOUSESPEED)
    int  reg_sensitivity  = 10;    // 1..20 (registry MouseSensitivity)

    bool applied = false;

    // salva estado original antes de mexer
    UINT orig_mouse_params[3]{};
    int  orig_speed = 10;

    void apply() {
        // pega originais
        SystemParametersInfoW(SPI_GETMOUSE, 0, orig_mouse_params, 0);
        SystemParametersInfoW(SPI_GETMOUSESPEED, 0, &orig_speed, 0);

        // 1) Mouse Precision -> aceleração
        // MouseThreshold1/2 = 0 desliga o "enhance pointer precision"
        UINT params[3] = {
            (UINT)(mouse_precision ? 6 : 0),
            (UINT)(mouse_precision ? 10 : 0),
            orig_mouse_params[2]
        };
        SystemParametersInfoW(SPI_SETMOUSE, 0, params, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

        // 2) Sensi global
        int sp = dpi_sensitivity;
        if (sp < 1) sp = 1;
        if (sp > 20) sp = 20;
        SystemParametersInfoW(SPI_SETMOUSESPEED, 0, (PVOID)(uintptr_t)sp, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);

        // 3) Registro do mouse
        HKEY hk = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Mouse", 0, KEY_SET_VALUE, &hk) == ERROR_SUCCESS) {
            wchar_t buf[16]{};
            swprintf(buf, 16, L"%d", reg_sensitivity);
            RegSetValueExW(hk, L"MouseSensitivity", 0, REG_SZ, (const BYTE*)buf, (DWORD)((wcslen(buf) + 1) * sizeof(wchar_t)));

            const wchar_t* t1 = mouse_precision ? L"6" : L"0";
            const wchar_t* t2 = mouse_precision ? L"10" : L"0";
            RegSetValueExW(hk, L"MouseThreshold1", 0, REG_SZ, (const BYTE*)t1, (DWORD)((wcslen(t1) + 1) * sizeof(wchar_t)));
            RegSetValueExW(hk, L"MouseThreshold2", 0, REG_SZ, (const BYTE*)t2, (DWORD)((wcslen(t2) + 1) * sizeof(wchar_t)));

            RegCloseKey(hk);
        }

        // 4) 0.5ms timer
        if (low_latency) {
            timeBeginPeriod(1);
        } else {
            timeEndPeriod(1);
        }

        // 5) Tracking / Flick -> mesma coisa via mouse params (zona de aceleração)
        if (!tracking || !flick) {
            UINT p[3] = {0, 0, 0};
            SystemParametersInfoW(SPI_SETMOUSE, 0, p, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        }

        applied = true;
    }

    void restore() {
        SystemParametersInfoW(SPI_SETMOUSE, 0, orig_mouse_params, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        SystemParametersInfoW(SPI_SETMOUSESPEED, 0, (PVOID)(uintptr_t)orig_speed, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        timeEndPeriod(1);
        applied = false;
    }
};
