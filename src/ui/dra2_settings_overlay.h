#pragma once

#include "config/pc_config.h"

#if defined(PS2X_ENABLE_DEBUG_UI) && !defined(PLATFORM_VITA)
#include "ps2_debug_panel.h"
#endif

#include <array>
#include <filesystem>

class PS2Runtime;

namespace dra2
{

class Dra2SettingsOverlay
{
public:
    explicit Dra2SettingsOverlay(std::filesystem::path userConfigPath);

    void initialize();
    void shutdown();
    void draw(PS2Runtime &runtime);

private:
    void drawFpsHud();
    void drawSettingsWindow(PS2Runtime &runtime);

    std::filesystem::path m_userConfigPath;
    bool m_initialized = false;
    bool m_showSettings = false;
    bool m_dirty = false;

    std::array<float, 120> m_frameTimeHistory{};
    size_t m_historyIndex = 0;

#if defined(PS2X_ENABLE_DEBUG_UI) && !defined(PLATFORM_VITA)
    PS2DebugPanel m_debugPanel;
#endif
};

} // namespace dra2
