#ifndef APP_HPP
#define APP_HPP

#include "pch.hpp" // IWYU pragma: export
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"
#include "scene/Scene.hpp"

class App {
public:
    enum class State {
        START,
        UPDATE,
        END,
    };

    State GetCurrentState() const { return m_CurrentState; }

    void Start();

    void Update();

    void End(); // NOLINT(readability-convert-member-functions-to-static)
    
    ResourceManager& GetResourceManager() { return *m_ResourceManager; }
    SoundManager& GetSoundManager() { return *m_SoundManager; }

private:
    void ValidTask();

private:
    State m_CurrentState = State::START;
    std::unique_ptr<ResourceManager> m_ResourceManager;
    std::unique_ptr<SoundManager> m_SoundManager;
    std::unique_ptr<Scene> m_CurrentScene;
};

#endif
