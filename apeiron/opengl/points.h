#ifndef APEIRON_OPENGL_POINTS_H
#define APEIRON_OPENGL_POINTS_H


#include <vector>
#include "apeiron/engine/render_stats.h"
#include "apeiron/engine/vertex.h"
#include "apeiron/opengl/vertex_array.h"


namespace apeiron::opengl {


class Points final : public Vertex_array
{
public:
  Points() = default;
  explicit Points(const std::vector<engine::Vertex_simple>& vertices);
  explicit Points(const std::vector<engine::Vertex_color>& vertices);

  void init(const std::vector<engine::Vertex_simple>& vertices);
  void init(const std::vector<engine::Vertex_color>& vertices);

  void set_size(float size) { point_size_ = size; }

  void render() const override;
  void render(std::uint32_t start, std::uint32_t count) const override;
  [[nodiscard]] engine::Render_stats render_stats() const override { return {1, 0}; }
  [[nodiscard]] engine::Render_stats render_stats([[maybe_unused]] std::uint32_t start,
      [[maybe_unused]] std::uint32_t count) const override { return {1, 0}; }

private:
  float point_size_ = 1.0f;
};


}  // namespace apeiron::opengl


#endif  // APEIRON_OPENGL_POINTS_H
