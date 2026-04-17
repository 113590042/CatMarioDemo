#ifndef DEATH_SCENE_HPP
#define DEATH_SCENE_HPP

#include "scene/Scene.hpp"
#include "Util/GameObject.hpp"
#include "Util/Text.hpp"
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"

class DeathScene : public Scene {
public:
    DeathScene(ResourceManager& resources, SoundManager& sound);
    ~DeathScene() override = default;

    void Update() override;
    void Draw() override;

    bool IsFinished() const override { return m_Finished; }
    std::unique_ptr<Scene> GetNextScene() override;

private:
    ResourceManager& m_Resources;
    SoundManager& m_Sound;
    bool m_Finished = false;
    float m_Timer = 0.0f;
    
    std::shared_ptr<Util::GameObject> m_DeathText;
    std::shared_ptr<Util::GameObject> m_PlayerIcon;
    
    static constexpr float DISPLAY_TIME = 2.0f;
};

#endif
