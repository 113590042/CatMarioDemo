#ifndef ENTITY_FACTORY_HPP
#define ENTITY_FACTORY_HPP

#include "object/Entity.hpp"
#include "manager/ResourceManager.hpp"
#include <glm/vec2.hpp>
#include <memory>
#include <cstdint>

class EntityFactory {
public:
    static std::shared_ptr<Entity> Create(uint8_t id, glm::ivec2 fixedPos, ResourceManager& resources);
};

#endif
