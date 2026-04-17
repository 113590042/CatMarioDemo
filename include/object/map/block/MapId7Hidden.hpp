#ifndef MAPID7HIDDEN_HPP
#define MAPID7HIDDEN_HPP

#include "object/block/Block.hpp"

class MapId7Hidden : public QuestionBlock {
public:
  static constexpr unsigned char kMapId = 7;
  MapId7Hidden(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
