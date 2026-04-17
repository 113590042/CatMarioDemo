#ifndef BACKGROUND_MAP_OBJECT_BASE_HPP
#define BACKGROUND_MAP_OBJECT_BASE_HPP

#include "object/Entity.hpp"

class BackgroundMapObjectBase : public DecorativeEntity {
public:
  BackgroundMapObjectBase(const std::shared_ptr<Core::Drawable> &drawable,
                          const glm::ivec2 &fixedPos, const glm::ivec2 &size,
                          float zIndex = 0.2f);
};

#endif
