#ifndef SOUND_MANAGER_HPP
#define SOUND_MANAGER_HPP

#include "Util/BGM.hpp"
#include "Util/SFX.hpp"
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

enum class BGMId {
    NONE = 0,
    FIELD = 1,      // field.ogg
    DUNGEON = 2,    // dungeon.ogg
    STAR = 3,       // star4.ogg
    CASTLE = 4,     // castle.ogg
    PUYO = 5        // puyo.ogg
};

enum class SFXId {
    NONE = 0,
    JUMP = 1,           // jump.ogg
    BLOCK_COIN = 2,     // brockcoin.ogg (Manually added from assets)
    BLOCK_BREAK = 3,    // brockbreak.ogg
    COIN = 4,           // coin.ogg
    HUMI = 5,           // humi.ogg
    KOURA = 6,          // koura.ogg
    DOKAN = 7,          // dokan.ogg
    BLOCK_KINOKO = 8,   // brockkinoko.ogg
    POWERUP = 9,        // powerup.ogg
    KIRRA = 10,         // kirra.ogg
    GOAL = 11,          // goal.ogg
    DEATH = 12,         // death.ogg
    PSWITCH = 13,       // Pswitch.ogg
    JUMP_BLOCK = 14,    // jumpBlock.ogg
    HINT_BLOCK = 15,    // hintBlock.ogg
    STAGE_CLEAR = 16,   // 4-clear.ogg
    ALL_CLEAR = 17,     // allclear.ogg
    TEKI_FIRE = 18      // tekifire.ogg
};

class SoundManager {
public:
    SoundManager();
    ~SoundManager() = default;

    // BGM Controls
    void PlayBGM(BGMId id, bool loop = true);
    void StopBGM();
    void SetBGMVolume(int volume); // 0-128
    
    // SFX Controls
    void PlaySFX(SFXId id, int loop = 0);
    void SetSFXVolume(int volume); // 0-128

    // Global toggle
    void SetMute(bool mute) { m_Muted = mute; if (mute) StopBGM(); }
    bool IsMuted() const { return m_Muted; }

private:
    void LoadAllAssets();

    std::map<BGMId, std::shared_ptr<Util::BGM>> m_BGMs;
    std::map<SFXId, std::shared_ptr<Util::SFX>> m_SFXs;

    BGMId m_CurrentBGM = BGMId::NONE;
    bool m_Muted = false;
    int m_BGMVolume = 64;
    int m_SFXVolume = 100;
};

#endif
