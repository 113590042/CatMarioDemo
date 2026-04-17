#include "core/App.hpp"
#include "Core/Context.hpp"
#include "scene/TitleScene.hpp"

#include "Util/Image.hpp"
#include "Util/Input.hpp"
#include "Util/Keycode.hpp"
#include "Util/Logger.hpp"
#include "Util/Renderer.hpp"

#include "manager/TextManager.hpp"
#include <SDL.h>

void App::Start() {
    auto context = Core::Context::GetInstance();
    context->SetWindowWidth(480);
    context->SetWindowHeight(420);
    
    LOG_DEBUG("Compile-time Constants - WIDTH: {}, HEIGHT: {}", WINDOW_WIDTH, WINDOW_HEIGHT);
    LOG_DEBUG("Runtime Context - WIDTH: {}, HEIGHT: {}", context->GetWindowWidth(), context->GetWindowHeight());

    if (SDL_Window* window = SDL_GL_GetCurrentWindow()) {
        SDL_SetWindowSize(window, 480, 420);
        SDL_SetWindowTitle(window, TextManager::Get(TextId::SYS_WINDOW_TITLE).c_str());
    }

    m_ResourceManager = std::make_unique<ResourceManager>();
    m_ResourceManager->LoadAll();

    m_SoundManager = std::make_unique<SoundManager>();
    
    // Start with Title Scene
    m_CurrentScene = std::make_unique<TitleScene>(*m_ResourceManager, *m_SoundManager);
    m_CurrentState = State::UPDATE;
}

void App::Update() {

    if (m_CurrentScene) {
        m_CurrentScene->Update();
        m_CurrentScene->Draw();

        // Scene Switching
        if (m_CurrentScene->IsFinished()) {
            if (auto next = m_CurrentScene->GetNextScene()) {
                m_CurrentScene = std::move(next);
            }
        }
    }

    if (Util::Input::IsKeyUp(Util::Keycode::ESCAPE) ||
        Util::Input::IfExit()) {
        m_CurrentState = State::END;
    }
}

void App::End() { // NOLINT(this method will mutate members in the future)
    LOG_TRACE("End");
}
