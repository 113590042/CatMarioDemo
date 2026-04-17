#ifndef SURFACE_IMAGE_HPP
#define SURFACE_IMAGE_HPP

#include <memory>
#include <SDL.h>
#include <glm/vec2.hpp>

#include "Core/Drawable.hpp"
#include "Core/Program.hpp"
#include "Core/Texture.hpp"
#include "Core/UniformBuffer.hpp"
#include "Core/VertexArray.hpp"

class SurfaceImage : public Core::Drawable {
public:
    explicit SurfaceImage(std::shared_ptr<SDL_Surface> surface);

    [[nodiscard]] glm::vec2 GetSize() const override { return m_Size; }
    void Draw(const Core::Matrices &data) override;

private:
    void InitProgram();
    void InitVertexArray();

    static constexpr int UNIFORM_SURFACE_LOCATION = 0;

    static std::shared_ptr<Core::Program> s_Program;
    static std::shared_ptr<Core::VertexArray> s_VertexArray;
    std::unique_ptr<Core::UniformBuffer<Core::Matrices>> m_UniformBuffer;

    std::unique_ptr<Core::Texture> m_Texture = nullptr;
    glm::vec2 m_Size;
};

#endif
