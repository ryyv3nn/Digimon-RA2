#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace dra2
{

enum class AspectRatioMode : int
{
    Auto = 0,
    Ratio4x3 = 1,
    Ratio16x9 = 2,
    Ratio21x9 = 3,
    Stretch = 4
};

enum class TextureFilterMode : int
{
    Nearest = 0,
    Bilinear = 1,
    Trilinear = 2
};

enum class PostShaderPreset : int
{
    None = 0,
    SharpBilinear = 1,
    FxaaLite = 2,
    Crt = 3
};

enum class FramePacingMode : int
{
    Host = 0,
    GuestVSync = 1,
    Uncapped = 2
};

struct PcConfig
{
    // [Display]
    int windowWidth = 1280;
    int windowHeight = 720;
    bool fullscreen = false;
    bool borderless = false;
    AspectRatioMode aspectRatio = AspectRatioMode::Ratio16x9;
    bool widescreenHack = true;

    // [Graphics]
    int internalScale = 2; // 1..8
    TextureFilterMode textureFilter = TextureFilterMode::Bilinear;
    int anisotropy = 8; // 1, 4, 8, 16
    int msaa = 4;       // 0, 2, 4, 8
    PostShaderPreset postShader = PostShaderPreset::SharpBilinear;
    float vibrance = 1.00f;
    float sharpness = 0.35f;

    // [Performance]
    int targetFps = 60; // 0 = uncapped
    bool vsync = true;
    FramePacingMode framePacing = FramePacingMode::Host;
    float eeClockScale = 1.00f;

    // [Overlay]
    bool showFpsHud = true;
    bool openSettingsOnBoot = false;
    int settingsHotkey = 290;   // Raylib KEY_F1
    int debugPanelHotkey = 291; // Raylib KEY_F2
};

PcConfig &activeConfig();

bool loadConfig(const std::filesystem::path &path, PcConfig &outConfig);
bool saveConfig(const std::filesystem::path &path, const PcConfig &config);
void clampConfig(PcConfig &config);

// Applies display/window/FPS settings immediately to the active Raylib host window.
void applyRuntimeDisplayAndPerformance(const PcConfig &config);

const char *toString(AspectRatioMode mode);
const char *toString(TextureFilterMode mode);
const char *toString(PostShaderPreset preset);
const char *toString(FramePacingMode mode);

} // namespace dra2
