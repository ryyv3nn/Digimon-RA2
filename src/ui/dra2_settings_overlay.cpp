#include "ui/dra2_settings_overlay.h"

#include "ps2_runtime.h"

#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
#include "imgui.h"
#include "rlImGui.h"
#include "raylib.h"
#endif

#include <algorithm>
#include <cstdio>

namespace dra2
{

Dra2SettingsOverlay::Dra2SettingsOverlay(std::filesystem::path userConfigPath)
    : m_userConfigPath(std::move(userConfigPath))
{
}

void Dra2SettingsOverlay::initialize()
{
#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
    if (m_initialized)
        return;

    // PS2DebugPanel::initialize() sets up rlImGui once.
    m_debugPanel.initialize();
    m_debugPanel.setVisible(false);

    const PcConfig &cfg = activeConfig();
    m_showSettings = cfg.openSettingsOnBoot;
    applyRuntimeDisplayAndPerformance(cfg);
    m_initialized = true;
#endif
}

void Dra2SettingsOverlay::shutdown()
{
#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
    if (!m_initialized)
        return;

    m_debugPanel.shutdown();
    m_initialized = false;
#endif
}

void Dra2SettingsOverlay::draw(PS2Runtime &runtime)
{
#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
    if (!m_initialized)
        return;

    PcConfig &cfg = activeConfig();

    if (IsKeyPressed(cfg.settingsHotkey))
        m_showSettings = !m_showSettings;
    if (IsKeyPressed(cfg.debugPanelHotkey))
        m_debugPanel.toggleVisible();

    const float dtMs = GetFrameTime() * 1000.0f;
    m_frameTimeHistory[m_historyIndex] = dtMs;
    m_historyIndex = (m_historyIndex + 1) % m_frameTimeHistory.size();

    if (cfg.showFpsHud || m_showSettings)
    {
        rlImGuiBegin();
        if (cfg.showFpsHud)
            drawFpsHud();
        if (m_showSettings)
            drawSettingsWindow(runtime);
        rlImGuiEnd();
    }

    if (m_debugPanel.isVisible())
    {
        m_debugPanel.draw(runtime);
    }
#else
    (void)runtime;
#endif
}

void Dra2SettingsOverlay::drawFpsHud()
{
#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
    const PcConfig &cfg = activeConfig();
    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_NoMove;

    ImGui::SetNextWindowPos(ImVec2(12.0f, 12.0f), ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.60f);

    if (ImGui::Begin("##dra2_fps_hud", nullptr, flags))
    {
        const int fps = GetFPS();
        const float ms = GetFrameTime() * 1000.0f;
        ImGui::Text("DRA2 PC | %d FPS (%.2f ms) | %dx%d | %dx Scale",
                    fps, ms, GetScreenWidth(), GetScreenHeight(), cfg.internalScale);
        ImGui::TextDisabled("F1: Graphics & FPS Settings   F2: PS2 Debug");
    }
    ImGui::End();
#endif
}

void Dra2SettingsOverlay::drawSettingsWindow(PS2Runtime &runtime)
{
#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
    (void)runtime;
    PcConfig &cfg = activeConfig();

    ImGui::SetNextWindowSize(ImVec2(480.0f, 520.0f), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Digimon Rumble Arena 2 — Graphics & FPS Settings", &m_showSettings))
    {
        ImGui::End();
        return;
    }

    bool changed = false;

    if (ImGui::BeginTabBar("Dra2SettingsTabs"))
    {
        if (ImGui::BeginTabItem("Display"))
        {
            static constexpr int kPresets[][2] = {
                {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440}, {3840, 2160}
            };
            static constexpr const char *kPresetNames[] = {
                "1280x720 (720p)", "1600x900", "1920x1080 (1080p)", "2560x1440 (1440p)", "3840x2160 (4K)"
            };

            if (ImGui::BeginCombo("Resolution Preset", "Select preset..."))
            {
                for (int i = 0; i < 5; ++i)
                {
                    if (ImGui::Selectable(kPresetNames[i]))
                    {
                        cfg.windowWidth = kPresets[i][0];
                        cfg.windowHeight = kPresets[i][1];
                        changed = true;
                    }
                }
                ImGui::EndCombo();
            }

            changed |= ImGui::InputInt("Window Width", &cfg.windowWidth, 16, 128);
            changed |= ImGui::InputInt("Window Height", &cfg.windowHeight, 16, 128);
            changed |= ImGui::Checkbox("Fullscreen", &cfg.fullscreen);
            changed |= ImGui::Checkbox("Borderless Window", &cfg.borderless);

            static constexpr const char *kAspectItems[] = {"Auto", "4:3 (Original)", "16:9 (Widescreen)", "21:9 (Ultrawide)", "Stretch"};
            int aspectIdx = static_cast<int>(cfg.aspectRatio);
            if (ImGui::Combo("Aspect Ratio", &aspectIdx, kAspectItems, 5))
            {
                cfg.aspectRatio = static_cast<AspectRatioMode>(aspectIdx);
                changed = true;
            }
            changed |= ImGui::Checkbox("Widescreen Projection Hack (.text.renderCommon)", &cfg.widescreenHack);

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Graphics"))
        {
            changed |= ImGui::SliderInt("Internal Resolution Scale", &cfg.internalScale, 1, 8, "%dx");
            ImGui::TextDisabled("Effective target: %dx%d", 640 * cfg.internalScale, 448 * cfg.internalScale);

            static constexpr const char *kFilterItems[] = {"Nearest (Sharp Pixels)", "Bilinear", "Trilinear"};
            int filterIdx = static_cast<int>(cfg.textureFilter);
            if (ImGui::Combo("Texture Filtering", &filterIdx, kFilterItems, 3))
            {
                cfg.textureFilter = static_cast<TextureFilterMode>(filterIdx);
                changed = true;
            }

            static constexpr int kAnisoVals[] = {1, 4, 8, 16};
            static constexpr const char *kAnisoLabels[] = {"1x (Off)", "4x", "8x", "16x"};
            int anisoIdx = 2;
            for (int i = 0; i < 4; ++i)
                if (kAnisoVals[i] == cfg.anisotropy)
                    anisoIdx = i;
            if (ImGui::Combo("Anisotropic Filtering", &anisoIdx, kAnisoLabels, 4))
            {
                cfg.anisotropy = kAnisoVals[anisoIdx];
                changed = true;
            }

            static constexpr int kMsaaVals[] = {0, 2, 4, 8};
            static constexpr const char *kMsaaLabels[] = {"Off", "2x MSAA", "4x MSAA", "8x MSAA"};
            int msaaIdx = 2;
            for (int i = 0; i < 4; ++i)
                if (kMsaaVals[i] == cfg.msaa)
                    msaaIdx = i;
            if (ImGui::Combo("Anti-Aliasing (MSAA)", &msaaIdx, kMsaaLabels, 4))
            {
                cfg.msaa = kMsaaVals[msaaIdx];
                changed = true;
            }

            static constexpr const char *kShaderItems[] = {"None", "Sharp Bilinear", "FXAA Lite", "CRT Scanlines"};
            int shaderIdx = static_cast<int>(cfg.postShader);
            if (ImGui::Combo("Post-Processing Shader", &shaderIdx, kShaderItems, 4))
            {
                cfg.postShader = static_cast<PostShaderPreset>(shaderIdx);
                changed = true;
            }

            changed |= ImGui::SliderFloat("Sharpness", &cfg.sharpness, 0.0f, 1.0f, "%.2f");
            changed |= ImGui::SliderFloat("Color Vibrance", &cfg.vibrance, 0.50f, 1.50f, "%.2f");

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Performance / FPS"))
        {
            static constexpr int kFpsPresets[] = {0, 30, 60, 120, 144, 240};
            static constexpr const char *kFpsLabels[] = {"Uncapped", "30", "60", "120", "144", "240"};
            ImGui::Text("Quick FPS Target:");
            for (int i = 0; i < 6; ++i)
            {
                if (i > 0)
                    ImGui::SameLine();
                if (ImGui::Button(kFpsLabels[i]))
                {
                    cfg.targetFps = kFpsPresets[i];
                    cfg.framePacing = (kFpsPresets[i] == 0) ? FramePacingMode::Uncapped : FramePacingMode::Host;
                    changed = true;
                }
            }

            changed |= ImGui::SliderInt("Custom FPS Limit (0 = Uncapped)", &cfg.targetFps, 0, 360);
            changed |= ImGui::Checkbox("VSync", &cfg.vsync);

            static constexpr const char *kPacingItems[] = {"Host Timer", "Guest VSync Locked", "Uncapped"};
            int pacingIdx = static_cast<int>(cfg.framePacing);
            if (ImGui::Combo("Frame Pacing", &pacingIdx, kPacingItems, 3))
            {
                cfg.framePacing = static_cast<FramePacingMode>(pacingIdx);
                changed = true;
            }

            changed |= ImGui::SliderFloat("EE Clock Scale (Experimental)", &cfg.eeClockScale, 0.50f, 4.00f, "%.2fx");
            changed |= ImGui::Checkbox("Show FPS HUD", &cfg.showFpsHud);

            ImGui::Separator();
            ImGui::Text("Frametime (ms) — Live: %d FPS", GetFPS());
            ImGui::PlotLines("##frametime",
                             m_frameTimeHistory.data(),
                             static_cast<int>(m_frameTimeHistory.size()),
                             static_cast<int>(m_historyIndex),
                             nullptr, 0.0f, 33.3f, ImVec2(-1.0f, 80.0f));

            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    if (changed)
    {
        clampConfig(cfg);
        applyRuntimeDisplayAndPerformance(cfg);
        m_dirty = true;
    }

    ImGui::Separator();
    if (ImGui::Button("Apply & Save INI"))
    {
        clampConfig(cfg);
        applyRuntimeDisplayAndPerformance(cfg);
        if (saveConfig(m_userConfigPath, cfg))
            m_dirty = false;
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset Defaults"))
    {
        cfg = PcConfig{};
        applyRuntimeDisplayAndPerformance(cfg);
        m_dirty = true;
    }
    if (m_dirty)
    {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "(Unsaved changes)");
    }

    ImGui::End();
#endif
}

} // namespace dra2
