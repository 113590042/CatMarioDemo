#ifndef MAP_BLOCK_HPP
#define MAP_BLOCK_HPP

#include <glm/vec2.hpp>
#include <memory>
#include "Util/GameObject.hpp"

struct MapBlock {
    glm::ivec2 worldPos;
    std::shared_ptr<Util::GameObject> gameObject;
    int type;
};

#endif
