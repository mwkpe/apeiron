#ifndef APEIRON_OPENGL_TRIANGLES_H
#define APEIRON_OPENGL_TRIANGLES_H


#include <cstdint>
#include <vector>
#include "apeiron/engine/render_stats.h"
#include "apeiron/engine/vertex.h"
#include "apeiron/opengl/vertex_array.h"


namespace apeiron::opengl {


class Triangles final : public Vertex_array
{
public:
  Triangles() = default;
  template<typename T> explicit Triangles(const std::vector<T>& vertices);

  template<typename T> void init(const std::vector<T>& vertices);

  void render() const override;
  void render(std::uint32_t start, std::uint32_t count) const override;

  [[nodiscard]] engine::Render_stats render_stats() const override { return {1, vertex_count_ / 3}; }
  [[nodiscard]] engine::Render_stats render_stats([[maybe_unused]] std::uint32_t start,
      std::uint32_t count) const override { return {1, count / 3}; }
};


}  // namespace apeiron::opengl


#endif  // APEIRON_OPENGL_TRIANGLES_H
