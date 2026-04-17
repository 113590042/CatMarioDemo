#include "scene/DeathScene.hpp"
#include "scene/GameScene.hpp"
#include "object/entity/Player.hpp"
#include "util/CoordinateConverter.hpp"
#include "Util/Renderer.hpp"
#include "Util/Color.hpp"
#include "core/ResourceIndices.hpp"
#include <string>

DeathScene::DeathScene(ResourceManager& resources, SoundManager& sound)
    : m_Resources(resources), m_Sound(sound) {
    
    // 1. Player Icon
    if (auto img = m_Resources.GetImage(ID_PLAYER_STAND, CAT_PLAYER)) {
        m_PlayerIcon = std::make_shared<Util::GameObject>(img, 50.0f);
        m_PlayerIcon->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(210.0f, 240.0f, 0.0f);
        m_PlayerIcon->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
    }

    // 2. Death Count Text
    std::string livesStr = " x " + std::to_string(Player::GetLives());
    auto textDrawable = std::make_shared<Util::Text>(
        RESOURCE_DIR "assets/sazanami-gothic.ttf", 24,
        livesStr,
        Util::Color::FromRGB(255, 255, 255)
    );
    m_DeathText = std::make_shared<Util::GameObject>(textDrawable, 60.0f);
    m_DeathText->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(270.0f, 242.0f, 0.0f);
    m_DeathText->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
}

void DeathScene::Update() {
    m_Timer += 0.016f; // Rough estimate for dt if not provided
    if (m_Timer >= DISPLAY_TIME) {
        m_Finished = true;
    }
}

void DeathScene::Draw() {
    // Clear screen with black
    // Util::Renderer::SetClearColor({0, 0, 0, 1}); // If supported
    
    if (m_PlayerIcon) m_PlayerIcon->Draw();
    if (m_DeathText) m_DeathText->Draw();
}

std::unique_ptr<Scene> DeathScene::GetNextScene() {
    return std::make_unique<GameScene>(m_Resources, m_Sound);
}
