#ifndef UTIL_COORDINATE_CONVERTER_HPP
#define UTIL_COORDINATE_CONVERTER_HPP

#include <glm/glm.hpp>

/**
 * @brief Absolute Top-Left Origin Coordinate Converter.
 * Maps Game(0,0) -> PTSD(-640, 360).
 */
namespace Util {
class CoordinateConverter {
public:
    static constexpr float SCALE = 1.0f; // Strictly 1:1

    /**
     * @brief Maps world coords directly to PTSD logic space.
     * Use this for ALL object positioning.
     */
    static glm::vec2 MapToPTSD(const float worldX, const float worldY, const float cameraX) {
        // Absolute Left: -640. Absolute Top: 90.
        float ptsX = (worldX - cameraX) - 640.0f;
        float ptsY = 90 - worldY;
        return { ptsX, ptsY };
    }

    static glm::vec2 ConvertScale(const glm::vec2& scale) {
        return scale;
    }

    static glm::vec2 ConvertTranslation(const glm::vec2& pos) {
        return pos;
    }
};
} // namespace Util

#endif
