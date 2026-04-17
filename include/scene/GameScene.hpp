#ifndef GAME_SCENE_HPP
#define GAME_SCENE_HPP

#include "scene/Scene.hpp"
#include "core/LevelScript.hpp"
#include "manager/ResourceManager.hpp"
#include "manager/SoundManager.hpp"
#include "object/Entity.hpp"
#include <vector>
#include <memory>

#include "object/entity/Player.hpp"

class GameScene : public Scene {
public:
    GameScene(ResourceManager& resources, SoundManager& sound);
    ~GameScene() override = default;

    void Update() override;
    void Draw() override;

    bool IsFinished() const override { return m_Finished; }
    std::unique_ptr<Scene> GetNextScene() override;

private:
    void ProcessBlockSpawnRequests();
    void LoadScriptedEntities();
    void ProcessTriggerRegions();
    void SpawnTriggerAction(TriggerRegionKind kind, const TriggerRegionSpec& region);

    ResourceManager& m_Resources;
    SoundManager& m_Sound;
    bool m_Finished = false;
    bool m_Cleared = false;
    float m_DeathTimer = 0.0f;
    const float DEATH_DELAY = 1.5f; // Duration for death animation

    float m_CameraX = 0.0f;
    float m_CameraY = 0.0f;
    const float CAMERA_CENTER_X = 240.0f;
    int m_ClearThresholdX = 0;

    std::unique_ptr<Util::GameObject> m_Background;
    std::unique_ptr<Player> m_Player;

    std::vector<std::shared_ptr<Entity>> m_Entities;
    std::vector<TriggerRegionSpec> m_TriggerRegions;
    std::vector<bool> m_TriggerFired;
};

#endif
