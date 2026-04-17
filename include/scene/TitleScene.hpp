#ifndef TITLES_SCENE_HPP
#define TITLES_SCENE_HPP

#include "scene/Scene.hpp"
#include "Util/GameObject.hpp"
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"
#include "Util/Text.hpp"

class TitleScene : public Scene {
public:
    TitleScene(ResourceManager& resources, SoundManager& sound);
    ~TitleScene() override = default;

    void Update() override;
    void Draw() override;

    bool IsFinished() const override { return m_Finished; }
    std::unique_ptr<Scene> GetNextScene() override;

private:
    ResourceManager& m_Resources;
    SoundManager& m_Sound; // Re-integrated for GameScene compatibility
    bool m_Finished = false;
    
    // Title Logo / Decorations (Preserved exactly as restored by user)
    std::shared_ptr<Util::GameObject> m_TitleImage;
    std::vector<std::shared_ptr<Util::GameObject>> m_Decorations;
    std::shared_ptr<Util::GameObject> m_StartText;
};

#endif
