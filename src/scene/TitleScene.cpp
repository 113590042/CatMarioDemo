#include "scene/TitleScene.hpp"
#include "scene/GameScene.hpp"
#include "Util/Input.hpp"
#include "Util/Keycode.hpp"
#include "Util/Logger.hpp"
#include "core/ResourceIndices.hpp"
#include "manager/TextManager.hpp"
#include "util/CoordinateConverter.hpp"

TitleScene::TitleScene(ResourceManager& resources, SoundManager& sound)
    : m_Resources(resources), m_Sound(sound) {
    
    LOG_INFO("Reconstructing TitleScene (Re-integrating SoundManager while preserving visuals)");

    // 0. Default BGM (otom[1] - Field)
    m_Sound.PlayBGM(BGMId::FIELD);

    // 1. Background Image (Centered in 480x420 logic area)
    const auto bg = std::make_shared<Util::GameObject>(m_Resources.GetLevelBackground(), 0.0f);
    bg->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(240.0f, 210.0f, 0.0f);
    bg->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
    m_Decorations.push_back(bg);

    // 2. Title Logo (worldX=240, worldY=100)
    if (auto logo = m_Resources.GetImage(ID_TITLE_MAIN, CAT_PLAYER)) {
        m_TitleImage = std::make_shared<Util::GameObject>(logo, 50.0f); 
        m_TitleImage->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(240.0f, 100.0f, 0.0f); 
        m_TitleImage->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.2f, 1.2f});
    }

    // 3. Ground Layers (Bottom of 480 height)
    for (int i = 0; i < 16; ++i) { // Cover 0-480 width
        const float x_pos = static_cast<float>(i) * 30.0f + 15.0f;
        
        if (auto groundRow1 = m_Resources.GetImage(5, CAT_BLOCK)) {
            auto block = std::make_shared<Util::GameObject>(groundRow1, 25.0f); 
            block->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(x_pos, 405.0f, 0.0f); 
            block->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
            m_Decorations.push_back(block);
        }
        if (auto groundRow2 = m_Resources.GetImage(6, CAT_BLOCK)) {
            auto block = std::make_shared<Util::GameObject>(groundRow2, 20.0f); 
            block->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(x_pos, 435.0f, 0.0f); 
            block->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
            m_Decorations.push_back(block);
        }
    }

    // 4. Decorations (Hills, Grass)
    if (auto grassImg = m_Resources.GetImage(1, CAT_BACKGROUND)) {
        const auto grass = std::make_shared<Util::GameObject>(grassImg, 15.0f); 
        grass->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(240.0f, 375.0f, 0.0f);
        grass->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
        m_Decorations.push_back(grass);
    }

    if (auto hillImg = m_Resources.GetImage(ID_BG_0, CAT_BACKGROUND)) {
        const auto hill = std::make_shared<Util::GameObject>(hillImg, 10.0f);
        hill->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(420.0f, 360.0f, 0.0f);
        hill->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
        m_Decorations.push_back(hill);
    }

    // Player (On Ground)
    if (auto player = m_Resources.GetImage(ID_PLAYER_FRAME0, CAT_PLAYER)) {
        const auto cat = std::make_shared<Util::GameObject>(player, 30.0f);
        cat->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(100.0f, 372.0f, 0.0f); 
        cat->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
        m_Decorations.push_back(cat);
    }


    // Start Hint Text
    auto textDrawable = std::make_shared<Util::Text>(
        RESOURCE_DIR "assets/sazanami-gothic.ttf", 20,
        TextManager::Get(TextId::UI_PRESS_ENTER),
        Util::Color::FromRGB(0, 0, 0)
    );
    m_StartText = std::make_shared<Util::GameObject>(textDrawable, 60.0f);
    m_StartText->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(250.0f, 210.0f, 0.0f);
    m_StartText->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
}

void TitleScene::Update() {
    if (Util::Input::IsKeyDown(Util::Keycode::Z) || 
        Util::Input::IsKeyDown(Util::Keycode::SPACE) ||
        Util::Input::IsKeyDown(Util::Keycode::RETURN)) {
        LOG_INFO("Starting Game...");
        m_Finished = true;
    }
}

void TitleScene::Draw() {
    for (auto& deco : m_Decorations) {
        deco->Draw();
    }
    if (m_TitleImage) {
        m_TitleImage->Draw();
    }
    if (m_StartText) {
        m_StartText->Draw();
    }
}

std::unique_ptr<Scene> TitleScene::GetNextScene() {
    return std::make_unique<GameScene>(m_Resources, m_Sound);
}
