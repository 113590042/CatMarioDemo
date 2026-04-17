#include "core/LevelScript.hpp"

const std::vector<ScriptedBlockSpec>& GetLevel1_1ScriptedBlocks() {
    static const std::vector<ScriptedBlockSpec> kBlocks = {
        {8 * 30 * 100, 9 * 30 * 100, ScriptedBlockKind::EVADE_COIN},
        {13 * 30 * 100, 9 * 30 * 100, ScriptedBlockKind::APPROX_ITEM},
        {14 * 30 * 100, 5 * 30 * 100, ScriptedBlockKind::KURI},
        {35 * 30 * 100, 7 * 30 * 100, ScriptedBlockKind::HIDDEN_MULTI_POISON},
        {47 * 30 * 100, 9 * 30 * 100, ScriptedBlockKind::APPROX_BAD_ITEM},
        {59 * 30 * 100, 9 * 30 * 100, ScriptedBlockKind::MULTI_COIN},
        {67 * 30 * 100, 9 * 30 * 100, ScriptedBlockKind::APPROX_BAD_ITEM},
        {103 * 29 * 100, (5 * 29 - 12) * 100, ScriptedBlockKind::HIDDEN_MULTI_POISON},
    };
    return kBlocks;
}

const std::vector<TriggerRegionSpec>& GetLevel1_1TriggerRegions() {
    static const std::vector<TriggerRegionSpec> kTriggers = {
        {19, 0, 3, 17, TriggerRegionKind::SINGLE_DROP_KURI},
        {53, 0, 4, 17, TriggerRegionKind::SINGLE_DROP_KURI},
        {112, 0, 2, 17, TriggerRegionKind::RAIN_KURI},
        {117, 1, 5, 1, TriggerRegionKind::SIDE_KURI},
        {49, 4, 3, 1, TriggerRegionKind::FALLING_BLOCK},
        {72, 12, 5, 1, TriggerRegionKind::FALLING_BLOCK},
    };
    return kTriggers;
}

const std::vector<DecorativeSpec>& GetLevel1_1Decoratives() {
    static const std::vector<DecorativeSpec> kDecoratives = {
        {103 * 29 * 100, (5 * 29 - 12 + 10) * 100, 3},
    };
    return kDecoratives;
}
