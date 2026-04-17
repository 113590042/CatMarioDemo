#include "scene/ClearScene.hpp"
#include "scene/TitleScene.hpp"
#include "Util/Color.hpp"
#include "util/CoordinateConverter.hpp"

ClearScene::ClearScene(ResourceManager& resources, SoundManager& sound)
    : m_Resources(resources), m_Sound(sound) {
    m_Sound.StopBGM();
    m_Sound.PlaySFX(SFXId::STAGE_CLEAR);

    auto clearDrawable = std::make_shared<Util::Text>(
        RESOURCE_DIR "assets/sazanami-gothic.ttf", 28,
        "STAGE CLEAR",
        Util::Color::FromRGB(255, 255, 255)
    );
    m_ClearText = std::make_shared<Util::GameObject>(clearDrawable, 50.0f);
    m_ClearText->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(140.0f, 180.0f, 0.0f);
    m_ClearText->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});

    auto subDrawable = std::make_shared<Util::Text>(
        RESOURCE_DIR "assets/sazanami-gothic.ttf", 18,
        "LEVEL 1-1 COMPLETE",
        Util::Color::FromRGB(255, 255, 180)
    );
    m_SubText = std::make_shared<Util::GameObject>(subDrawable, 50.0f);
    m_SubText->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(122.0f, 225.0f, 0.0f);
    m_SubText->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
}

void ClearScene::Update() {
    m_Timer += 0.016f;
    if (m_Timer >= DISPLAY_TIME) {
        m_Finished = true;
    }
}

void ClearScene::Draw() {
    if (m_ClearText) {
        m_ClearText->Draw();
    }
    if (m_SubText) {
        m_SubText->Draw();
    }
}

std::unique_ptr<Scene> ClearScene::GetNextScene() {
    return std::make_unique<TitleScene>(m_Resources, m_Sound);
}
