#ifndef APEIRON_OPENGL_QUAD_H
#define APEIRON_OPENGL_QUAD_H


#include <glm/glm.hpp>
#include "apeiron/engine/primitive.h"
#include "apeiron/engine/render_stats.h"
#include "apeiron/engine/vertex.h"
#include "apeiron/opengl/vertex_array.h"


namespace apeiron::opengl {


class Quad final : public Vertex_array
{
public:
  Quad() = default;

  Quad(float width, float height, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});
  Quad(float width, float height, const glm::vec4& color, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});
  Quad(float width, float height, const glm::mat4& color, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});

  Quad(const glm::vec2& size, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});
  Quad(const glm::vec2& size, const glm::vec4& color, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});
  Quad(const glm::vec2& size, const glm::mat4& color, engine::Face face = engine::Face::Front,
      const glm::vec3& position = glm::vec3{0.0f});

  template<typename T = engine::Vertex> void init(float width, float height,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});
  template<typename T = engine::Vertex> void init(float width, float height, const glm::vec4& color,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});
  template<typename T = engine::Vertex> void init(float width, float height, const glm::mat4& color,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});

  template<typename T = engine::Vertex> void init(const glm::vec2& size,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});
  template<typename T = engine::Vertex> void init(const glm::vec2& size, const glm::vec4& color,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});
  template<typename T = engine::Vertex> void init(const glm::vec2& size, const glm::mat4& color,
      engine::Face face = engine::Face::Front, const glm::vec3& position = glm::vec3{0.0f});

  void render() const override;
  [[nodiscard]] engine::Render_stats render_stats() const override { return {1, vertex_count_ / 3}; }
};


}  // namespace apeiron::opengl


#endif  // APEIRON_OPENGL_QUAD_H
