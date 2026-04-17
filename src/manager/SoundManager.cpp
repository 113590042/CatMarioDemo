#include "manager/SoundManager.hpp"
#include "Util/Logger.hpp"
#include <algorithm>

SoundManager::SoundManager() {
    LoadAllAssets();
}

void SoundManager::PlayBGM(BGMId id, const bool loop) {
    if (m_Muted || id == BGMId::NONE) return;
    
    if (m_BGMs.count(id)) {
        m_CurrentBGM = id;
        m_BGMs[id]->SetVolume(m_BGMVolume);
        m_BGMs[id]->Play(loop ? -1 : 0);
    } else {
        LOG_WARN("BGM not found: {}", static_cast<int>(id));
    }
}

void SoundManager::StopBGM() {
    if (m_CurrentBGM != BGMId::NONE && m_BGMs.count(m_CurrentBGM)) {
        m_BGMs[m_CurrentBGM]->FadeOut(500); // Smooth stop
        m_CurrentBGM = BGMId::NONE;
    }
}

void SoundManager::SetBGMVolume(const int volume) {
    m_BGMVolume = std::clamp(volume, 0, 128);
    if (m_CurrentBGM != BGMId::NONE && m_BGMs.count(m_CurrentBGM)) {
        m_BGMs[m_CurrentBGM]->SetVolume(m_BGMVolume);
    }
}

void SoundManager::PlaySFX(SFXId id, const int loop) {
    if (m_Muted || id == SFXId::NONE) return;

    if (m_SFXs.count(id)) {
        m_SFXs[id]->SetVolume(m_SFXVolume);
        m_SFXs[id]->Play(loop);
    } else {
        LOG_WARN("SFX not found: {}", static_cast<int>(id));
    }
}

void SoundManager::SetSFXVolume(const int volume) {
    m_SFXVolume = std::clamp(volume, 0, 128);
    for (auto& [fst, snd] : m_SFXs) {
        snd->SetVolume(m_SFXVolume);
    }
}

void SoundManager::LoadAllAssets() {
    // Helper to add BGM
    auto addBGM = [&](BGMId id, const std::string& path) {
        try {
            m_BGMs[id] = std::make_shared<Util::BGM>(RESOURCE_DIR "BGM/" + path);
        } catch (...) {
            LOG_ERROR("Failed to load BGM: {}", path);
        }
    };

    // Helper to add SFX
    auto addSFX = [&](SFXId id, const std::string& path) {
        try {
            m_SFXs[id] = std::make_shared<Util::SFX>(RESOURCE_DIR "SE/" + path);
        } catch (...) {
            LOG_ERROR("Failed to load SFX: {}", path);
        }
    };

    // BGM Mappings
    addBGM(BGMId::FIELD, "field.mp3");
    addBGM(BGMId::DUNGEON, "dungeon.mp3");
    addBGM(BGMId::STAR, "star4.mp3");
    addBGM(BGMId::CASTLE, "castle.mp3");
    addBGM(BGMId::PUYO, "puyo.mp3");

    // SFX Mappings
    addSFX(SFXId::JUMP, "jump.mp3");
    addSFX(SFXId::BLOCK_COIN, "brockcoin.mp3");
    addSFX(SFXId::BLOCK_BREAK, "brockbreak.mp3");
    addSFX(SFXId::COIN, "coin.mp3");
    addSFX(SFXId::HUMI, "humi.mp3");
    addSFX(SFXId::KOURA, "koura.mp3");
    addSFX(SFXId::DOKAN, "dokan.mp3");
    addSFX(SFXId::BLOCK_KINOKO, "brockkinoko.mp3");
    addSFX(SFXId::POWERUP, "powerup.mp3");
    addSFX(SFXId::KIRRA, "kirra.mp3");
    addSFX(SFXId::GOAL, "goal.mp3");
    addSFX(SFXId::DEATH, "death.mp3");
    addSFX(SFXId::PSWITCH, "Pswitch.mp3");
    addSFX(SFXId::JUMP_BLOCK, "jumpBlock.mp3");
    addSFX(SFXId::HINT_BLOCK, "hintBlock.mp3");
    addSFX(SFXId::STAGE_CLEAR, "4-clear.mp3");
    addSFX(SFXId::ALL_CLEAR, "allclear.mp3");
    addSFX(SFXId::TEKI_FIRE, "tekifire.mp3");
}
