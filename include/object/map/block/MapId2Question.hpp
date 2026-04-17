#ifndef MAPID2QUESTION_HPP
#define MAPID2QUESTION_HPP

#include "object/block/Block.hpp"

class MapId2Question : public QuestionBlock {
public:
  static constexpr unsigned char kMapId = 2;
  MapId2Question(const std::shared_ptr<Core::Drawable>& drawable, const glm::ivec2& fixedPos);
};

#endif
