#ifndef LEVEL_SCRIPT_HPP
#define LEVEL_SCRIPT_HPP

#include <vector>

enum class ScriptedBlockKind {
    EVADE_COIN,
    COIN,
    KURI,
    APPROX_ITEM,
    APPROX_BAD_ITEM,
    MULTI_COIN,
    MULTI_KURI,
    HIDDEN_MULTI_POISON
};

struct ScriptedBlockSpec {
    int fixedX;
    int fixedY;
    ScriptedBlockKind kind;
};

enum class TriggerRegionKind {
    SINGLE_DROP_KURI,
    RAIN_KURI,
    SIDE_KURI,
    FALLING_BLOCK,
    CLEAR
};

struct TriggerRegionSpec {
    int tileX;
    int tileY;
    int tileWidth;
    int tileHeight;
    TriggerRegionKind kind;
};

struct DecorativeSpec {
    int fixedX;
    int fixedY;
    int resourceId;
};

const std::vector<ScriptedBlockSpec>& GetLevel1_1ScriptedBlocks();
const std::vector<TriggerRegionSpec>& GetLevel1_1TriggerRegions();
const std::vector<DecorativeSpec>& GetLevel1_1Decoratives();

#endif
