#include "game_overrides.h"
#include "ps2_runtime.h"
#include "config/pc_config.h"

#include <cstdint>
#include <iostream>

namespace dra2::overrides
{
namespace
{
    // Verified section map of Digimon Rumble Arena 2 (USA, SLUS_210.67, v1.02)
    // Entry: 0x00100008 | CRC32: 0xA6702034 | Size: 4,453,128 bytes
    constexpr uint32_t kSectionTextStart               = 0x00100000u;
    constexpr uint32_t kSectionVuTextStart             = 0x004103E0u;
    constexpr uint32_t kSectionTextureManagerStart     = 0x00414220u;
    constexpr uint32_t kSectionSortAndCullSceneStart   = 0x00415CF0u;
    constexpr uint32_t kSectionUpdateNodeGraphStart    = 0x00417EE8u;
    constexpr uint32_t kSectionCollisionStart          = 0x0041AB20u;
    constexpr uint32_t kSectionSyncSkeletonStart       = 0x0041EAA8u;
    constexpr uint32_t kSectionAiNodegraphStart        = 0x00421A70u;
    constexpr uint32_t kSectionRenderMeshInstances     = 0x00423780u;
    constexpr uint32_t kSectionRenderCommonStart       = 0x00425640u;
    constexpr uint32_t kSectionDrawingStart            = 0x00427900u;

    void applySlus21067Overrides(PS2Runtime &runtime)
    {
        (void)runtime;
        (void)kSectionTextStart;
        (void)kSectionVuTextStart;
        (void)kSectionTextureManagerStart;
        (void)kSectionSortAndCullSceneStart;
        (void)kSectionUpdateNodeGraphStart;
        (void)kSectionCollisionStart;
        (void)kSectionSyncSkeletonStart;
        (void)kSectionAiNodegraphStart;
        (void)kSectionRenderMeshInstances;
        (void)kSectionRenderCommonStart;
        (void)kSectionDrawingStart;

        const PcConfig &cfg = activeConfig();
        std::cout << "[DRA2] Registered SLUS_210.67 override "
                  << "(scale=" << cfg.internalScale << "x, "
                  << "aspect=" << toString(cfg.aspectRatio) << ", "
                  << "target_fps=" << cfg.targetFps << ", "
                  << "widescreen=" << (cfg.widescreenHack ? "on" : "off") << ")"
                  << std::endl;

        // Hook roadmap once Ghidra symbol CSV + recompilation are generated:
        // 1. Bind stripped PS2 SDK / IOPRP280 calls via ps2_game_overrides::bindAddressHandler(...)
        // 2. Hook .text.renderCommon (0x00425640) for widescreen projection & aspect ratio override
        // 3. Hook .text.sortAndCullScene (0x00415CF0) to widen frustum culling for 16:9 / 21:9
        // 4. Hook .text.updateNodeGraph (0x00417EE8) + .text.collision (0x0041AB20) for 120/144/240 FPS pacing
        // 5. Hook .text.renderMeshInstances (0x00423780) & .text.textureManager (0x00414220) for HD GPU renderer
    }
} // namespace
} // namespace dra2::overrides

PS2_REGISTER_GAME_OVERRIDE(
    "Digimon Rumble Arena 2 (USA)",
    "SLUS_210.67",
    0x00100008u,
    0xA6702034u,
    dra2::overrides::applySlus21067Overrides);
