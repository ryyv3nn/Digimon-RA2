#include "config/pc_config.h"
#include "ui/dra2_settings_overlay.h"

#include "ps2_runtime.h"

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

namespace
{
    std::filesystem::path resolveElfPath(int argc, char *argv[])
    {
        if (argc >= 2 && argv[1] && argv[1][0] != '\0')
            return std::filesystem::path(argv[1]);

#if defined(DRA2_DEFAULT_BOOT_ELF)
        const std::filesystem::path defaultPath(DRA2_DEFAULT_BOOT_ELF);
        if (std::filesystem::exists(defaultPath))
            return defaultPath;
#endif

        const std::filesystem::path localElf = std::filesystem::current_path() / "game_data" / "SLUS_210.67";
        if (std::filesystem::exists(localElf))
            return localElf;

        throw std::runtime_error(
            "SLUS_210.67 not found. Extract your legal USA ISO with tools/extract_iso.py "
            "or pass the path to SLUS_210.67 as argv[1].");
    }

    void loadInitialConfiguration(const std::filesystem::path &userIniPath)
    {
        auto &cfg = dra2::activeConfig();
        const std::filesystem::path defaultIni = std::filesystem::current_path() / "dra2_pc.default.ini";
        const std::filesystem::path repoDefaultIni = std::filesystem::current_path() / "config" / "dra2_pc.default.ini";

        if (std::filesystem::exists(defaultIni))
            dra2::loadConfig(defaultIni, cfg);
        else if (std::filesystem::exists(repoDefaultIni))
            dra2::loadConfig(repoDefaultIni, cfg);

        if (std::filesystem::exists(userIniPath))
            dra2::loadConfig(userIniPath, cfg);

        dra2::clampConfig(cfg);
    }
} // namespace

int main(int argc, char *argv[])
{
    try
    {
        const std::filesystem::path userIniPath = std::filesystem::current_path() / "dra2_pc.user.ini";
        loadInitialConfiguration(userIniPath);

        const std::filesystem::path elfPath = resolveElfPath(argc, argv);

        PS2Runtime runtime;
        dra2::Dra2SettingsOverlay overlay(userIniPath);

#if defined(DRA2_ENABLE_SETTINGS_UI) && !defined(PLATFORM_VITA)
        runtime.setDebugUiCallbacks(
            [](PS2Runtime &, void *userData)
            {
                static_cast<dra2::Dra2SettingsOverlay *>(userData)->initialize();
            },
            [](PS2Runtime &rt, void *userData)
            {
                static_cast<dra2::Dra2SettingsOverlay *>(userData)->draw(rt);
            },
            [](PS2Runtime &, void *userData)
            {
                static_cast<dra2::Dra2SettingsOverlay *>(userData)->shutdown();
            },
            &overlay);
#endif

        if (!runtime.initialize("Digimon Rumble Arena 2 — PC Port (SLUS-21067)"))
        {
            std::cerr << "[DRA2] Failed to initialize PS2Runtime." << std::endl;
            return 1;
        }

        dra2::applyRuntimeDisplayAndPerformance(dra2::activeConfig());

        if (!runtime.loadELF(elfPath.string()))
        {
            std::cerr << "[DRA2] Failed to load ELF: " << elfPath << std::endl;
            return 1;
        }

        runtime.run();
        std::_Exit(0);
    }
    catch (const std::exception &ex)
    {
        std::cerr << "[DRA2] Fatal error: " << ex.what() << std::endl;
    }
    catch (...)
    {
        std::cerr << "[DRA2] Fatal unknown error." << std::endl;
    }

    std::_Exit(1);
}
