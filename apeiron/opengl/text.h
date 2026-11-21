#ifndef APEIRON_OPENGL_TEXT_H
#define APEIRON_OPENGL_TEXT_H


#include <cstdint>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <tuple>

#include <glm/glm.hpp>

#include "apeiron/engine/entity.h"
#include "apeiron/engine/font.h"
#include "apeiron/engine/render_stats.h"
#include "apeiron/engine/vertex.h"
#include "apeiron/opengl/meshset.h"


namespace apeiron::opengl {


class Text final : public engine::Entity
{
public:
  bool operator==(std::string_view rhs) const noexcept { return text_ == rhs; }
  bool operator!=(std::string_view rhs) const noexcept { return text_ != rhs; }

  template<typename T = engine::Vertex> void init(std::string_view text,
      const engine::Font<T>& font, opengl::Usage_hint hint = opengl::Usage_hint::Static);
  template<typename T = engine::Vertex> void update(std::string_view text,
      const engine::Font<T>& font);

  void set_visible(std::uint32_t start, std::uint32_t count)
  {
    visible_start_ = start;
    visible_count_ = count;
  }

  void reset_visible() { set_visible(0, std::numeric_limits<std::uint32_t>::max()); }

  void render() const override { meshset_.render(visible_start_, visible_count_); }

  [[nodiscard]] engine::Render_stats render_stats() const override
  {
    return meshset_.render_stats(visible_start_, visible_count_);
  }

private:
  std::string text_;
  Meshset meshset_;
  std::uint32_t visible_start_ = 0;
  std::uint32_t visible_count_ = std::numeric_limits<std::uint32_t>::max();
};


struct Text_part
{
  std::string text;
  glm::vec3 offset;
};


class Multi_text final : public engine::Entity
{
public:
  template<typename T = engine::Vertex> void init(std::span<Text_part> text_parts,
      const engine::Font<T>& font, opengl::Usage_hint hint = opengl::Usage_hint::Static);
  template<typename T = engine::Vertex> void update(std::span<Text_part> text_parts,
      const engine::Font<T>& font);

  void set_visible(std::uint32_t start, std::uint32_t count)
  {
    visible_start_ = start;
    visible_count_ = count;
  }

  void reset_visible() { set_visible(0, std::numeric_limits<std::uint32_t>::max()); }

  void render() const override { meshset_.render(visible_start_, visible_count_); }

  [[nodiscard]] engine::Render_stats render_stats() const override
  {
    return meshset_.render_stats(visible_start_, visible_count_);
  }

private:
  Meshset meshset_;
  std::uint32_t visible_start_ = 0;
  std::uint32_t visible_count_ = std::numeric_limits<std::uint32_t>::max();
};


}  // namespace apeiron::opengl


#endif  // APEIRON_OPENGL_TEXT_H
