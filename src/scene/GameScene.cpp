#include "scene/GameScene.hpp"
#include "scene/ClearScene.hpp"
#include "scene/DeathScene.hpp"
#include "object/block/Block.hpp"
#include "object/block/CoinItem.hpp"
#include "object/entity/Kuri.hpp"
#include "object/entity/PoisonMushroom.hpp"
#include "object/entity/Player.hpp"
#include "object/hazard/FallingBlock.hpp"
#include "Util/Input.hpp"
#include "Util/Keycode.hpp"
#include "Util/Logger.hpp"
#include "Util/Time.hpp"
#include "core/LevelData.hpp"
#include "core/ResourceIndices.hpp"
#include "object/EntityFactory.hpp"
#include "util/CoordinateConverter.hpp"
#include <cstdint>
#include <algorithm>
#include <memory>

GameScene::GameScene(ResourceManager &resources, SoundManager &sound)
    : m_Resources(resources), m_Sound(sound) {
  
  Entity::SetResourceManager(&m_Resources);

  LOG_INFO("Entering GameScene with Coordinate Compensation");

  m_CameraX = 0.0f;
  m_CameraY = 0.0f;

  if (auto bgImg = m_Resources.GetLevelBackground()) {
    m_Background = std::make_unique<Util::GameObject>(bgImg, 0.0f);
    m_Background->m_Transform.translation = Util::CoordinateConverter::ConvertTranslation({0.0f, 0.0f});
    m_Background->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});
  }

  for (int j = 0; j < LEVEL_TILE_COLUMNS; ++j) {
    for (int i = 0; i < LEVEL_TILE_ROWS; ++i) {
      if (const uint8_t id = LEVEL1_1[i][j]; id != 0) {
        // Standard 30px grid with no manual patches
        const glm::ivec2 fixedPos = {j * 30 * 100, i * 30 * 100};
        if (auto entity = EntityFactory::Create(id, fixedPos, m_Resources)) {
          m_Entities.push_back(entity);
        }
      }
    }
  }

  LoadScriptedEntities();

  int lastSolidColumn = 0;
  for (int j = 0; j < LEVEL_TILE_COLUMNS; ++j) {
    for (int i = 0; i < LEVEL_TILE_ROWS; ++i) {
      if (LEVEL1_1[i][j] != 0) {
        lastSolidColumn = std::max(lastSolidColumn, j);
      }
    }
  }
  m_ClearThresholdX = (lastSolidColumn + 2) * 3000;

  m_Player = std::make_unique<Player>();
  m_Player->SetFixedPos({5600, 32000});
  m_Sound.PlayBGM(BGMId::FIELD);
}

void GameScene::Update() {
  // Get Delta Time (dt) from PTSD Framework
  float dt = Util::Time::GetDeltaTimeMs() / 1000.0f;

  if (m_Player) {
    m_Player->Update(dt, m_CameraX, m_Resources, m_Sound, m_Entities);

    float targetX = (m_Player->GetFixedPos().x / 100.0f) - CAMERA_CENTER_X;
    if (targetX < m_CameraX)
      targetX = m_CameraX;

    const float LEVEL_WIDTH = LEVEL_TILE_COLUMNS * 30.0f;
    const float SCREEN_WIDTH = 480.0f;
    if (targetX > LEVEL_WIDTH - SCREEN_WIDTH)
      targetX = LEVEL_WIDTH - SCREEN_WIDTH;
    if (targetX < 0.0f)
      targetX = 0.0f;

    m_CameraX = targetX;
  }

  for (auto &entity : m_Entities) {
    // Pass both dt, cameraX, player position, and the full entities list for collision resolution
    glm::ivec2 playerPos =
        m_Player ? m_Player->GetFixedPos() : glm::ivec2(0, 0);
    entity->Update(dt, m_CameraX, playerPos, m_Entities);
  }

  ProcessBlockSpawnRequests();
  ProcessTriggerRegions();
  m_Entities.erase(
      std::remove_if(
          m_Entities.begin(),
          m_Entities.end(),
          [](const std::shared_ptr<Entity>& entity) {
            return !entity || entity->IsDead();
          }),
      m_Entities.end());

  if (!m_Cleared && m_Player && !m_Player->IsDead() &&
      m_Player->GetFixedPos().x >= m_ClearThresholdX) {
    m_Cleared = true;
    m_Finished = true;
  }

  if (m_Player && m_Player->IsDead()) {
    m_DeathTimer += dt;
    if (m_DeathTimer >= DEATH_DELAY) {
        m_Finished = true;
    }
  }

  if (Util::Input::IsKeyDown(Util::Keycode::B)) {
    m_Finished = true;
  }
}

void GameScene::Draw() {
  if (m_Background)
    m_Background->Draw();
  for (const auto &entity : m_Entities) {
    entity->Draw(m_CameraX);
  }
  if (m_Player) {
    m_Player->Draw(m_CameraX);
  }
}

std::unique_ptr<Scene> GameScene::GetNextScene() {
    if (m_Cleared) {
        return std::make_unique<ClearScene>(m_Resources, m_Sound);
    }
    if (m_Player && m_Player->IsDead()) {
        return std::make_unique<DeathScene>(m_Resources, m_Sound);
    }
    return nullptr;
}

void GameScene::ProcessBlockSpawnRequests() {
  const auto requests = Block::ConsumeSpawnRequests();
  for (const auto& request : requests) {
    switch (request.kind) {
    case BlockSpawnKind::COIN_POPUP: {
      if (auto drawable = m_Resources.GetImage(ID_ITEM_0, CAT_ITEM)) {
        m_Entities.push_back(std::make_shared<CoinPopupEntity>(drawable, 35.0f, request.fixedPos));
        m_Sound.PlaySFX(SFXId::BLOCK_COIN);
      }
      break;
    }
    case BlockSpawnKind::KURI_POPUP:
    case BlockSpawnKind::PIPE_KURI_POPUP: {
      const int spriteId = (request.kind == BlockSpawnKind::PIPE_KURI_POPUP) ? ID_ENEMY_5 : ID_ENEMY_0;
      if (auto drawable = m_Resources.GetImage(spriteId, CAT_ENEMY)) {
        auto kuri = std::make_shared<Kuri>(drawable, 30.0f, request.fixedPos);
        kuri->SetFixedVel({0, (request.kind == BlockSpawnKind::PIPE_KURI_POPUP) ? -1600 : -800});
        m_Entities.push_back(kuri);
        m_Sound.PlaySFX((request.kind == BlockSpawnKind::PIPE_KURI_POPUP) ? SFXId::TEKI_FIRE : SFXId::BLOCK_KINOKO);
      }
      break;
    }
    case BlockSpawnKind::POISON_MUSHROOM_POPUP: {
      if (auto drawable = m_Resources.GetImage(ID_ENEMY_102, CAT_ENEMY)) {
        auto mushroom = std::make_shared<PoisonMushroom>(drawable, 30.0f, request.fixedPos);
        mushroom->SetFixedVel({240, -700});
        m_Entities.push_back(mushroom);
        m_Sound.PlaySFX(SFXId::BLOCK_KINOKO);
      }
      break;
    }
    }
  }
}

void GameScene::LoadScriptedEntities() {
  if (auto drawable = m_Resources.GetImage(2, CAT_BLOCK)) {
    for (const auto& block : GetLevel1_1ScriptedBlocks()) {
      ScriptedQuestionBehavior behavior = ScriptedQuestionBehavior::COIN;
      switch (block.kind) {
      case ScriptedBlockKind::EVADE_COIN:
        behavior = ScriptedQuestionBehavior::EVADE_COIN;
        break;
      case ScriptedBlockKind::COIN:
        behavior = ScriptedQuestionBehavior::COIN;
        break;
      case ScriptedBlockKind::KURI:
        behavior = ScriptedQuestionBehavior::KURI;
        break;
      case ScriptedBlockKind::APPROX_ITEM:
        behavior = ScriptedQuestionBehavior::APPROX_ITEM;
        break;
      case ScriptedBlockKind::APPROX_BAD_ITEM:
        behavior = ScriptedQuestionBehavior::APPROX_BAD_ITEM;
        break;
      case ScriptedBlockKind::MULTI_COIN:
        behavior = ScriptedQuestionBehavior::MULTI_COIN;
        break;
      case ScriptedBlockKind::MULTI_KURI:
        behavior = ScriptedQuestionBehavior::MULTI_KURI;
        break;
      case ScriptedBlockKind::HIDDEN_MULTI_POISON:
        behavior = ScriptedQuestionBehavior::HIDDEN_MULTI_POISON;
        break;
      }
      m_Entities.push_back(std::make_shared<ScriptedQuestionBlock>(
          drawable, 10.0f, glm::ivec2(block.fixedX, block.fixedY), behavior));
    }
  }

  for (const auto& decorative : GetLevel1_1Decoratives()) {
    if (auto drawable = m_Resources.GetImage(decorative.resourceId, CAT_BACKGROUND)) {
      m_Entities.push_back(std::make_shared<DecorativeEntity>(
          drawable, -10.0f, glm::ivec2(decorative.fixedX, decorative.fixedY)));
    }
  }

  const int scriptedPipeXs[] = {102 * 3000, 106 * 3000};
  if (auto pipeTop = m_Resources.GetImage(ID_BLOCK_40, CAT_BLOCK)) {
    for (const int pipeX : scriptedPipeXs) {
      auto secondPipeTop = std::make_shared<PipeBlock>(
          pipeTop, 10.0f, glm::ivec2(pipeX, 9 * 3000), true);
      m_Entities.push_back(secondPipeTop);
      m_Entities.push_back(std::make_shared<DecorativeEntity>(
          pipeTop, 11.0f, glm::ivec2(pipeX, 9 * 3000)));
    }
  }
  if (auto pipeBody = m_Resources.GetImage(ID_BLOCK_41, CAT_BLOCK)) {
    for (const int pipeX : scriptedPipeXs) {
      for (int offset = 3000; offset <= 9000; offset += 3000) {
        auto secondPipeBody = std::make_shared<PipeBlock>(
            pipeBody, 10.0f, glm::ivec2(pipeX, 9 * 3000 + offset), false);
        m_Entities.push_back(secondPipeBody);
        m_Entities.push_back(std::make_shared<DecorativeEntity>(
            pipeBody, 11.0f, glm::ivec2(pipeX, 9 * 3000 + offset)));
      }
    }
  }

  constexpr int tileSize = 3000;
  m_TriggerRegions = GetLevel1_1TriggerRegions();
  m_TriggerFired.assign(m_TriggerRegions.size(), false);

  if (auto fallingDrawable = m_Resources.GetImage(1, CAT_BLOCK)) {
    for (const auto& region : m_TriggerRegions) {
      if (region.kind == TriggerRegionKind::FALLING_BLOCK) {
        auto falling = std::make_shared<FallingBlock>(
            fallingDrawable, 15.0f, glm::ivec2(region.tileX * tileSize, region.tileY * tileSize),
            glm::ivec2(region.tileWidth * tileSize, region.tileHeight * tileSize));
        m_Entities.push_back(falling);
      }
    }
  }
}

void GameScene::ProcessTriggerRegions() {
  if (!m_Player || m_Cleared || m_Player->IsDead()) {
    return;
  }

  constexpr int tileSize = 3000;
  const glm::ivec2 playerPos = m_Player->GetFixedPos();
  constexpr int playerWidth = 2500;
  constexpr int playerHeight = 3600;

  for (size_t i = 0; i < m_TriggerRegions.size(); ++i) {
    if (m_TriggerFired[i]) {
      continue;
    }

    const auto& region = m_TriggerRegions[i];
    const int regionX = region.tileX * tileSize;
    const int regionY = region.tileY * tileSize;
    const int regionWidth = region.tileWidth * tileSize;
    const int regionHeight = region.tileHeight * tileSize;

    const bool overlapX = playerPos.x + playerWidth > regionX &&
                          playerPos.x < regionX + regionWidth;
    const bool overlapY = playerPos.y + playerHeight > regionY &&
                          playerPos.y < regionY + regionHeight;

    if (!overlapX || !overlapY) {
      continue;
    }

    m_TriggerFired[i] = true;
    SpawnTriggerAction(region.kind, region);
  }
}

void GameScene::SpawnTriggerAction(const TriggerRegionKind kind, const TriggerRegionSpec& region) {
  constexpr int tileSize = 3000;

  auto spawnKuriAt = [&](glm::ivec2 fixedPos, glm::ivec2 fixedVel = {0, 0}) {
    if (auto drawable = m_Resources.GetImage(ID_ENEMY_0, CAT_ENEMY)) {
      auto kuri = std::make_shared<Kuri>(drawable, 30.0f, fixedPos);
      kuri->SetFixedVel(fixedVel);
      m_Entities.push_back(kuri);
    }
  };

  switch (kind) {
  case TriggerRegionKind::SINGLE_DROP_KURI:
    spawnKuriAt({region.tileX * tileSize + (region.tileWidth * tileSize) / 2, -4000}, {0, 0});
    m_Sound.PlaySFX(SFXId::TEKI_FIRE);
    break;
  case TriggerRegionKind::RAIN_KURI:
    for (int i = 0; i < 4; ++i) {
      spawnKuriAt({region.tileX * tileSize + i * tileSize, -3000}, {0, 0});
    }
    m_Sound.PlaySFX(SFXId::TEKI_FIRE);
    break;
  case TriggerRegionKind::SIDE_KURI:
    spawnKuriAt({region.tileX * tileSize + 3 * tileSize, region.tileY * tileSize + 2000}, {-600, 0});
    m_Sound.PlaySFX(SFXId::TEKI_FIRE);
    break;
  case TriggerRegionKind::FALLING_BLOCK:
    break;
  case TriggerRegionKind::CLEAR:
    m_Cleared = true;
    m_Finished = true;
    break;
  }
}
