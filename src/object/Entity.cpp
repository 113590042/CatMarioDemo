#include "object/Entity.hpp"
#include "manager/ResourceManager.hpp"
#include "util/CoordinateConverter.hpp"

ResourceManager* Entity::s_ResourceManager = nullptr;

void Entity::SetResourceManager(ResourceManager* resources) {
    s_ResourceManager = resources;
}

Entity::Entity(std::shared_ptr<Core::Drawable> drawable, float zIndex,
               glm::ivec2 fixedPos) {
  m_FixedPos = fixedPos;
  m_GameObject = std::make_shared<Util::GameObject>(drawable, zIndex);
}

void Entity::Draw(float cameraX) {
  if (!m_GameObject || !m_IsVisible)
    return;

  // Use per-entity size as anchor so large sprites (hill/cloud) don't drift.
  const float anchorX = static_cast<float>(m_Size.x) / 200.0f;
  const float anchorY = static_cast<float>(m_Size.y) / 200.0f;
  float wx = static_cast<float>(m_FixedPos.x) / 100.0f + anchorX;
  float wy = static_cast<float>(m_FixedPos.y) / 100.0f + anchorY;

  m_GameObject->m_Transform.translation = Util::CoordinateConverter::MapToPTSD(wx, wy, cameraX);
  m_GameObject->m_Transform.scale = Util::CoordinateConverter::ConvertScale({1.0f, 1.0f});

  m_GameObject->Draw();
}
