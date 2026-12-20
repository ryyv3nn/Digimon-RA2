#include "config/pc_config.h"

#include "raylib.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace dra2
{
namespace
{
    PcConfig g_activeConfig;

    std::string trim(std::string s)
    {
        auto notSpace = [](unsigned char c) { return !std::isspace(c); };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
        s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
        return s;
    }

    std::string toLower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    bool parseBool(const std::string &v, bool fallback)
    {
        const std::string low = toLower(v);
        if (low == "true" || low == "1" || low == "yes" || low == "on")
            return true;
        if (low == "false" || low == "0" || low == "no" || low == "off")
            return false;
        return fallback;
    }

    int parseInt(const std::string &v, int fallback)
    {
        try
        {
            return std::stoi(v);
        }
        catch (...)
        {
            return fallback;
        }
    }

    float parseFloat(const std::string &v, float fallback)
    {
        try
        {
            return std::stof(v);
        }
        catch (...)
        {
            return fallback;
        }
    }

    AspectRatioMode parseAspectRatio(const std::string &v)
    {
        const std::string low = toLower(v);
        if (low == "4:3")
            return AspectRatioMode::Ratio4x3;
        if (low == "16:9")
            return AspectRatioMode::Ratio16x9;
        if (low == "21:9")
            return AspectRatioMode::Ratio21x9;
        if (low == "stretch")
            return AspectRatioMode::Stretch;
        return AspectRatioMode::Auto;
    }

    TextureFilterMode parseTextureFilter(const std::string &v)
    {
        const std::string low = toLower(v);
        if (low == "nearest")
            return TextureFilterMode::Nearest;
        if (low == "trilinear")
            return TextureFilterMode::Trilinear;
        return TextureFilterMode::Bilinear;
    }

    PostShaderPreset parsePostShader(const std::string &v)
    {
        const std::string low = toLower(v);
        if (low == "none")
            return PostShaderPreset::None;
        if (low == "fxaa" || low == "fxaa_lite")
            return PostShaderPreset::FxaaLite;
        if (low == "crt")
            return PostShaderPreset::Crt;
        return PostShaderPreset::SharpBilinear;
    }

    FramePacingMode parseFramePacing(const std::string &v)
    {
        const std::string low = toLower(v);
        if (low == "guest_vsync")
            return FramePacingMode::GuestVSync;
        if (low == "uncapped")
            return FramePacingMode::Uncapped;
        return FramePacingMode::Host;
    }
} // namespace

PcConfig &activeConfig()
{
    return g_activeConfig;
}

void clampConfig(PcConfig &cfg)
{
    cfg.windowWidth = std::clamp(cfg.windowWidth, 640, 7680);
    cfg.windowHeight = std::clamp(cfg.windowHeight, 448, 4320);
    cfg.internalScale = std::clamp(cfg.internalScale, 1, 8);
    if (cfg.anisotropy != 1 && cfg.anisotropy != 4 && cfg.anisotropy != 8 && cfg.anisotropy != 16)
        cfg.anisotropy = 8;
    if (cfg.msaa != 0 && cfg.msaa != 2 && cfg.msaa != 4 && cfg.msaa != 8)
        cfg.msaa = 4;
    cfg.vibrance = std::clamp(cfg.vibrance, 0.50f, 1.50f);
    cfg.sharpness = std::clamp(cfg.sharpness, 0.00f, 1.00f);
    cfg.targetFps = std::clamp(cfg.targetFps, 0, 500);
    cfg.eeClockScale = std::clamp(cfg.eeClockScale, 0.50f, 4.00f);
}

bool loadConfig(const std::filesystem::path &path, PcConfig &outConfig)
{
    std::ifstream in(path);
    if (!in.is_open())
        return false;

    std::string section;
    std::string line;
    while (std::getline(in, line))
    {
        const auto hashPos = line.find('#');
        if (hashPos != std::string::npos)
            line.erase(hashPos);
        const auto semiPos = line.find(';');
        if (semiPos != std::string::npos)
            line.erase(semiPos);

        line = trim(line);
        if (line.empty())
            continue;

        if (line.front() == '[' && line.back() == ']')
        {
            section = toLower(trim(line.substr(1, line.size() - 2)));
            continue;
        }

        const auto eq = line.find('=');
        if (eq == std::string::npos)
            continue;

        const std::string key = toLower(trim(line.substr(0, eq)));
        const std::string val = trim(line.substr(eq + 1));

        if (section == "display")
        {
            if (key == "window_width")
                outConfig.windowWidth = parseInt(val, outConfig.windowWidth);
            else if (key == "window_height")
                outConfig.windowHeight = parseInt(val, outConfig.windowHeight);
            else if (key == "fullscreen")
                outConfig.fullscreen = parseBool(val, outConfig.fullscreen);
            else if (key == "borderless")
                outConfig.borderless = parseBool(val, outConfig.borderless);
            else if (key == "aspect_ratio")
                outConfig.aspectRatio = parseAspectRatio(val);
            else if (key == "widescreen_hack")
                outConfig.widescreenHack = parseBool(val, outConfig.widescreenHack);
        }
        else if (section == "graphics")
        {
            if (key == "internal_scale")
                outConfig.internalScale = parseInt(val, outConfig.internalScale);
            else if (key == "texture_filter")
                outConfig.textureFilter = parseTextureFilter(val);
            else if (key == "anisotropy")
                outConfig.anisotropy = parseInt(val, outConfig.anisotropy);
            else if (key == "msaa")
                outConfig.msaa = parseInt(val, outConfig.msaa);
            else if (key == "post_shader")
                outConfig.postShader = parsePostShader(val);
            else if (key == "vibrance")
                outConfig.vibrance = parseFloat(val, outConfig.vibrance);
            else if (key == "sharpness")
                outConfig.sharpness = parseFloat(val, outConfig.sharpness);
        }
        else if (section == "performance")
        {
            if (key == "target_fps")
                outConfig.targetFps = parseInt(val, outConfig.targetFps);
            else if (key == "vsync")
                outConfig.vsync = parseBool(val, outConfig.vsync);
            else if (key == "frame_pacing")
                outConfig.framePacing = parseFramePacing(val);
            else if (key == "ee_clock_scale")
                outConfig.eeClockScale = parseFloat(val, outConfig.eeClockScale);
        }
        else if (section == "overlay")
        {
            if (key == "show_fps_hud")
                outConfig.showFpsHud = parseBool(val, outConfig.showFpsHud);
            else if (key == "open_settings_on_boot")
                outConfig.openSettingsOnBoot = parseBool(val, outConfig.openSettingsOnBoot);
            else if (key == "settings_hotkey")
                outConfig.settingsHotkey = parseInt(val, outConfig.settingsHotkey);
            else if (key == "debug_panel_hotkey")
                outConfig.debugPanelHotkey = parseInt(val, outConfig.debugPanelHotkey);
        }
    }

    clampConfig(outConfig);
    return true;
}

bool saveConfig(const std::filesystem::path &path, const PcConfig &config)
{
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open())
        return false;

    out << std::fixed << std::setprecision(2);
    out << "# Digimon Rumble Arena 2 - User PC Configuration\n\n";
    out << "[Display]\n";
    out << "window_width = " << config.windowWidth << "\n";
    out << "window_height = " << config.windowHeight << "\n";
    out << "fullscreen = " << (config.fullscreen ? "true" : "false") << "\n";
    out << "borderless = " << (config.borderless ? "true" : "false") << "\n";
    out << "aspect_ratio = " << toString(config.aspectRatio) << "\n";
    out << "widescreen_hack = " << (config.widescreenHack ? "true" : "false") << "\n\n";

    out << "[Graphics]\n";
    out << "internal_scale = " << config.internalScale << "\n";
    out << "texture_filter = " << toString(config.textureFilter) << "\n";
    out << "anisotropy = " << config.anisotropy << "\n";
    out << "msaa = " << config.msaa << "\n";
    out << "post_shader = " << toString(config.postShader) << "\n";
    out << "vibrance = " << config.vibrance << "\n";
    out << "sharpness = " << config.sharpness << "\n\n";

    out << "[Performance]\n";
    out << "target_fps = " << config.targetFps << "\n";
    out << "vsync = " << (config.vsync ? "true" : "false") << "\n";
    out << "frame_pacing = " << toString(config.framePacing) << "\n";
    out << "ee_clock_scale = " << config.eeClockScale << "\n\n";

    out << "[Overlay]\n";
    out << "show_fps_hud = " << (config.showFpsHud ? "true" : "false") << "\n";
    out << "open_settings_on_boot = " << (config.openSettingsOnBoot ? "true" : "false") << "\n";
    out << "settings_hotkey = " << config.settingsHotkey << "\n";
    out << "debug_panel_hotkey = " << config.debugPanelHotkey << "\n";
    return true;
}

void applyRuntimeDisplayAndPerformance(const PcConfig &config)
{
    if (!IsWindowReady())
        return;

    if (config.vsync)
        SetWindowState(FLAG_VSYNC_HINT);
    else
        ClearWindowState(FLAG_VSYNC_HINT);

    if (config.framePacing == FramePacingMode::Uncapped || config.targetFps <= 0)
        SetTargetFPS(0);
    else
        SetTargetFPS(config.targetFps);

    if (config.fullscreen != IsWindowFullscreen())
        ToggleFullscreen();

    if (!config.fullscreen)
    {
        if (config.borderless)
            SetWindowState(FLAG_WINDOW_UNDECORATED);
        else
            ClearWindowState(FLAG_WINDOW_UNDECORATED);

        if (GetScreenWidth() != config.windowWidth || GetScreenHeight() != config.windowHeight)
            SetWindowSize(config.windowWidth, config.windowHeight);
    }
}

const char *toString(AspectRatioMode mode)
{
    switch (mode)
    {
    case AspectRatioMode::Ratio4x3:
        return "4:3";
    case AspectRatioMode::Ratio16x9:
        return "16:9";
    case AspectRatioMode::Ratio21x9:
        return "21:9";
    case AspectRatioMode::Stretch:
        return "stretch";
    default:
        return "auto";
    }
}

const char *toString(TextureFilterMode mode)
{
    switch (mode)
    {
    case TextureFilterMode::Nearest:
        return "nearest";
    case TextureFilterMode::Trilinear:
        return "trilinear";
    default:
        return "bilinear";
    }
}

const char *toString(PostShaderPreset preset)
{
    switch (preset)
    {
    case PostShaderPreset::None:
        return "none";
    case PostShaderPreset::FxaaLite:
        return "fxaa";
    case PostShaderPreset::Crt:
        return "crt";
    default:
        return "sharp_bilinear";
    }
}

const char *toString(FramePacingMode mode)
{
    switch (mode)
    {
    case FramePacingMode::GuestVSync:
        return "guest_vsync";
    case FramePacingMode::Uncapped:
        return "uncapped";
    default:
        return "host";
    }
}

} // namespace dra2
