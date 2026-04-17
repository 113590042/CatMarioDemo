#ifndef CLEAR_SCENE_HPP
#define CLEAR_SCENE_HPP

#include "scene/Scene.hpp"
#include "Util/GameObject.hpp"
#include "Util/Text.hpp"
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"

class ClearScene : public Scene {
public:
    ClearScene(ResourceManager& resources, SoundManager& sound);
    ~ClearScene() override = default;

    void Update() override;
    void Draw() override;

    bool IsFinished() const override { return m_Finished; }
    std::unique_ptr<Scene> GetNextScene() override;

private:
    ResourceManager& m_Resources;
    SoundManager& m_Sound;
    bool m_Finished = false;
    float m_Timer = 0.0f;

    std::shared_ptr<Util::GameObject> m_ClearText;
    std::shared_ptr<Util::GameObject> m_SubText;

    static constexpr float DISPLAY_TIME = 3.0f;
};

#endif
