#pragma once
#include "imgui.h"
#include "tweaks.hpp"
#include <string>
#include <vector>

struct MousePreset {
    std::string name;
    int dpi;
    int sens;
};

inline void draw_toggle_row(const char* label, bool& v, float width = 190.0f) {
    ImGui::PushID(label);
    ImGui::BeginGroup();

    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    // pill background
    ImVec2 pill_min(pos.x + width - 56, pos.y + 4);
    ImVec2 pill_max(pos.x + width - 4,  pos.y + 28);
    ImU32 bg = v ? IM_COL32(0, 150, 136, 255) : IM_COL32(45, 48, 56, 255);
    dl->AddRectFilled(pill_min, pill_max, bg, 12.0f);

    // knob
    float knob_r = 9.0f;
    float knob_cx = v ? (pill_max.x - 14.0f) : (pill_min.x + 14.0f);
    float knob_cy = (pill_min.y + pill_max.y) * 0.5f;
    dl->AddCircleFilled(ImVec2(knob_cx, knob_cy), knob_r, IM_COL32(235, 238, 242, 255));

    ImGui::InvisibleButton(label, ImVec2(width, 34));
    if (ImGui::IsItemClicked()) v = !v;

    // label
    ImGui::SetCursorScreenPos(ImVec2(pos.x + 12, pos.y + 6));
    ImGui::TextUnformatted(label);

    ImGui::EndGroup();
    ImGui::PopID();
}

inline void draw_brnotm_ui(MouseTweaks& tw, int& selected_mouse) {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 16.0f;
    style.FrameRounding  = 8.0f;
    style.GrabRounding   = 8.0f;
    style.WindowPadding  = ImVec2(18, 18);
    style.ItemSpacing    = ImVec2(12, 12);

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg]      = ImVec4(0.07f, 0.08f, 0.10f, 1.0f);
    c[ImGuiCol_ChildBg]       = ImVec4(0.09f, 0.10f, 0.13f, 1.0f);
    c[ImGuiCol_Border]        = ImVec4(0.22f, 0.24f, 0.30f, 0.60f);
    c[ImGuiCol_FrameBg]       = ImVec4(0.13f, 0.14f, 0.18f, 1.0f);
    c[ImGuiCol_Button]        = ImVec4(0.15f, 0.17f, 0.22f, 1.0f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.24f, 0.30f, 1.0f);
    c[ImGuiCol_Text]          = ImVec4(0.95f, 0.96f, 0.98f, 1.0f);
    c[ImGuiCol_TextDisabled]  = ImVec4(0.55f, 0.58f, 0.65f, 1.0f);
    c[ImGuiCol_CheckMark]     = ImVec4(0.45f, 0.75f, 1.0f, 1.0f);

    ImGui::SetNextWindowSize(ImVec2(1120, 720), ImGuiCond_FirstUseEver);
    ImGui::Begin("BrnOtm", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

    // ----- top bar -----
    ImGui::TextColored(ImVec4(0.45f, 0.75f, 1.0f, 1.0f), "BrnOtm");
    ImGui::SameLine();
    ImGui::TextDisabled("  Mouse Optimizer");
    ImGui::SameLine(ImGui::GetWindowWidth() - 210);
    if (ImGui::Button("Restaurar todas")) tw.restore();
    ImGui::SameLine();
    if (ImGui::Button("Aplicar todas")) tw.apply();

    ImGui::Separator();
    ImGui::Spacing();

    // ----- main area: left panel + center + right toggles -----
    float total_w = ImGui::GetWindowWidth();
    float left_w = 170.0f;
    float right_w = total_w - left_w - 60.0f;
    float main_h = 360.0f;

    ImGui::BeginChild("left_panel", ImVec2(left_w, main_h), true);
    ImGui::TextDisabled("STATUS");
    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.25f, 0.85f, 0.45f, 1.0f), "● Online");
    ImGui::TextDisabled("BrnOtm v1.0");
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    ImGui::Text("Sensi");
    ImGui::SliderInt("##sensi", &tw.dpi_sensitivity, 1, 20);
    ImGui::Text("Reg");
    ImGui::SliderInt("##reg", &tw.reg_sensitivity, 1, 20);
    ImGui::EndChild();

    ImGui::SameLine();

    // center mouse placeholder
    ImGui::BeginChild("center_panel", ImVec2(220, main_h), true);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 cp = ImGui::GetCursorScreenPos();
    ImVec2 center(cp.x + 110, cp.y + 170);
    dl->AddRectFilled(ImVec2(center.x - 42, center.y - 75), ImVec2(center.x + 42, center.y + 75), IM_COL32(230, 232, 238, 255), 28.0f);
    dl->AddRectFilled(ImVec2(center.x - 2, center.y - 75), ImVec2(center.x + 2, center.y - 20), IM_COL32(40, 42, 48, 255), 2.0f);
    dl->AddCircleFilled(ImVec2(center.x, center.y - 58), 7.0f, IM_COL32(40, 42, 48, 255));
    ImGui::SetCursorPosY(main_h - 30);
    ImGui::TextDisabled("Mouse Otimizado");
    ImGui::EndChild();

    ImGui::SameLine();

    // right toggles
    ImGui::BeginChild("right_panel", ImVec2(right_w - 8, main_h), true);
    ImGui::TextColored(ImVec4(0.45f, 0.75f, 1.0f, 1.0f), "TUDO OTIMIZADO");
    ImGui::Separator();
    ImGui::Spacing();

    draw_toggle_row("MOUSE PRECISION", tw.mouse_precision);
    draw_toggle_row("TRACKING",        tw.tracking);
    draw_toggle_row("SENSI",           tw.sensi);
    draw_toggle_row("FLICK",           tw.flick);
    draw_toggle_row("0.5MS",           tw.low_latency);
    draw_toggle_row("REGISTROS MOUSE", tw.registros);
    draw_toggle_row("ISLC / ISLC",     tw.islc);
    draw_toggle_row("SENSI X/Y",       tw.sensi_xy);
    draw_toggle_row("FLAGS",           tw.flags);
    draw_toggle_row("ACCESSIBILITY",   tw.accessibility);
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // mouse cards row
    static const char* mice[] = {
        "G PRO SUPERSTRIKE", "VIPER V3 PRO", "ATTACK SHARK R1", "ATTACK SHARK X3",
        "DELUX", "DRAGONFLY R1", "FALLEN PANTERA EC", "G PRO SUPERLIGHT",
        "ATTACK SHARK X11", "G403", "PULSAR X2H", "AJAZZ AJ179 PRO",
        "SCYROX V8", "WLMOUSE SWORD", "LAMZU"
    };
    int count = (int)(sizeof(mice) / sizeof(mice[0]));

    ImGui::BeginChild("mouse_list", ImVec2(0, 150), true);
    for (int i = 0; i < count; ++i) {
        bool sel = (selected_mouse == i);
        if (sel) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.24f, 0.32f, 1.0f));
        ImGui::BeginGroup();
        if (ImGui::Button("##m", ImVec2(86, 110))) selected_mouse = i;
        ImVec2 bmin = ImGui::GetItemRectMin();
        ImVec2 bmax = ImGui::GetItemRectMax();
        ImDrawList* d2 = ImGui::GetWindowDrawList();
        d2->AddRectFilled(ImVec2((bmin.x + bmax.x) * 0.5f - 12, bmin.y + 18),
                          ImVec2((bmin.x + bmax.x) * 0.5f + 12, bmin.y + 70),
                          IM_COL32(220, 222, 228, 255), 8.0f);
        d2->AddText(ImVec2(bmin.x + 4, bmax.y - 18), IM_COL32(220, 222, 228, 255), mice[i]);
        ImGui::EndGroup();
        if (sel) ImGui::PopStyleColor();
        if ((i + 1) % 8 != 0) ImGui::SameLine();
    }
    ImGui::EndChild();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextDisabled("Status: %s", tw.applied ? "otimizações aplicadas" : "pronto");

    ImGui::End();
}
