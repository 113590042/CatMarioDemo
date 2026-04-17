#include "core/SurfaceImage.hpp"
#include "Core/TextureUtils.hpp"

std::shared_ptr<Core::Program> SurfaceImage::s_Program = nullptr;
std::shared_ptr<Core::VertexArray> SurfaceImage::s_VertexArray = nullptr;

SurfaceImage::SurfaceImage(std::shared_ptr<SDL_Surface> surface) {
    if (s_Program == nullptr) {
        InitProgram();
    }
    if (s_VertexArray == nullptr) {
        InitVertexArray();
    }

    m_UniformBuffer = std::make_unique<Core::UniformBuffer<Core::Matrices>>(
        *s_Program, "Matrices", 0);

    m_Texture = std::make_unique<Core::Texture>(
        Core::SdlFormatToGlFormat(surface->format->format), surface->w,
        surface->h, surface->pixels);
    m_Size = {static_cast<float>(surface->w), static_cast<float>(surface->h)};
}

void SurfaceImage::Draw(const Core::Matrices &data) {
    m_UniformBuffer->SetData(0, data);

    m_Texture->Bind(UNIFORM_SURFACE_LOCATION);
    s_Program->Bind();
    s_Program->Validate();

    s_VertexArray->Bind();
    s_VertexArray->DrawTriangles();
}

void SurfaceImage::InitProgram() {
    s_Program = std::make_shared<Core::Program>(
        RESOURCE_DIR "PTSD/assets/shaders/Base.vert",
        RESOURCE_DIR "PTSD/assets/shaders/Base.frag");
    s_Program->Bind();

    GLint location = glGetUniformLocation(s_Program->GetId(), "surface");
    glUniform1i(location, UNIFORM_SURFACE_LOCATION);
}

void SurfaceImage::InitVertexArray() {
    s_VertexArray = std::make_shared<Core::VertexArray>();

    s_VertexArray->AddVertexBuffer(std::make_unique<Core::VertexBuffer>(
        std::vector<float>{-0.5F, 0.5F, -0.5F, -0.5F, 0.5F, -0.5F, 0.5F, 0.5F}, 2));

    s_VertexArray->AddVertexBuffer(std::make_unique<Core::VertexBuffer>(
        std::vector<float>{0.0F, 0.0F, 0.0F, 1.0F, 1.0F, 1.0F, 1.0F, 0.0F}, 2));

    s_VertexArray->SetIndexBuffer(
        std::make_unique<Core::IndexBuffer>(std::vector<unsigned int>{0, 1, 2, 0, 2, 3}));
}
