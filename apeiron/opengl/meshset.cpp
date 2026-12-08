#include "meshset.h"


#include <algorithm>
#include <glad/glad.h>
#include "apeiron/engine/vertex.h"


template<typename T> void apeiron::opengl::Meshset::init(const std::vector<T>& vertices,
    std::vector<Meshset_entry>&& entries, Usage_hint hint)
{
  entries_ = std::move(entries);
  set_buffers(vertices, hint);
}


template<typename T> void apeiron::opengl::Meshset::init(const std::vector<T>& vertices,
    const std::vector<Meshset_entry>& entries, Usage_hint hint)
{
  entries_ = entries;
  set_buffers(vertices, hint);
}


template<typename T> void apeiron::opengl::Meshset::update(const std::vector<T>& vertices,
    std::vector<Meshset_entry>&& entries)
{
  entries_ = std::move(entries);
  update_buffers(vertices);
}


template<typename T> void apeiron::opengl::Meshset::update(const std::vector<T>& vertices,
    const std::vector<Meshset_entry>& entries)
{
  entries_ = entries;
  update_buffers(vertices);
}


bool apeiron::opengl::Meshset::is_empty(std::uint32_t index) const
{
  if (auto entry = entry_at(index); entry) {
    return entry->vertex_count == 0;
  }

  return true;
}


auto apeiron::opengl::Meshset::entry_at(std::uint32_t index) const -> std::optional<Meshset_entry>
{
  if (index < index_offset_) {
    return std::nullopt;
  }

  if (const std::uint32_t i = index - index_offset_; i < entries_.size()) {
    return entries_[i];
  }

  return std::nullopt;
}


auto apeiron::opengl::Meshset::vertex_range(std::uint32_t start, std::uint32_t count) const
    -> std::optional<Vertex_range>
{
  if (start < index_offset_ || count == 0) {
    return std::nullopt;
  }

  const std::uint32_t first = start - index_offset_;

  if (first >= entry_count()) {
    return std::nullopt;
  }

  // Entries are stored back to back, so a range of them is one continuous block of vertices
  const std::uint32_t last = first + std::min(count, entry_count() - first) - 1;
  const std::uint32_t first_vertex = entries_[first].first_vertex;
  const auto& entry = entries_[last];

  return Vertex_range{first_vertex, entry.first_vertex + entry.vertex_count - first_vertex};
}


void apeiron::opengl::Meshset::render() const
{
  glBindVertexArray(vao_);
  glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertex_count_));
}


void apeiron::opengl::Meshset::render(std::uint32_t index) const
{
  if (auto entry = entry_at(index); entry) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, static_cast<GLint>(entry->first_vertex),
        static_cast<GLsizei>(entry->vertex_count));
  }
}


void apeiron::opengl::Meshset::render(std::uint32_t index, std::uint32_t count) const
{
  if (auto range = vertex_range(index, count); range) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, static_cast<GLint>(range->first_vertex),
        static_cast<GLsizei>(range->vertex_count));
  }
}


void apeiron::opengl::Meshset::render_sub(std::uint32_t index, std::uint32_t vertex_start,
    std::uint32_t vertex_count) const
{
  if (auto entry = entry_at(index); entry && vertex_start < entry->vertex_count) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, static_cast<GLint>(entry->first_vertex + vertex_start),
        static_cast<GLsizei>(std::min(vertex_count, entry->vertex_count - vertex_start)));
  }
}


void apeiron::opengl::Meshset::render_points() const
{
  glBindVertexArray(vao_);
  glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(vertex_count_));
}


void apeiron::opengl::Meshset::render_points(std::uint32_t index) const
{
  if (auto entry = entry_at(index); entry) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_POINTS, static_cast<GLint>(entry->first_vertex),
        static_cast<GLsizei>(entry->vertex_count));
  }
}


void apeiron::opengl::Meshset::render_points(std::uint32_t index, std::uint32_t count) const
{
  if (auto range = vertex_range(index, count); range) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_POINTS, static_cast<GLint>(range->first_vertex),
        static_cast<GLsizei>(range->vertex_count));
  }
}


void apeiron::opengl::Meshset::render_points_sub(std::uint32_t index, std::uint32_t vertex_start,
    std::uint32_t vertex_count) const
{
  if (auto entry = entry_at(index); entry && vertex_start < entry->vertex_count) {
    glBindVertexArray(vao_);
    glDrawArrays(GL_POINTS, static_cast<GLint>(entry->first_vertex + vertex_start),
        static_cast<GLsizei>(std::min(vertex_count, entry->vertex_count - vertex_start)));
  }
}


void apeiron::opengl::Meshset::render_batched(std::uint32_t count) const
{
  glBindVertexArray(vao_);
  glMultiDrawArraysIndirect(GL_TRIANGLES, nullptr, static_cast<GLint>(count), 0);
}


void apeiron::opengl::Meshset::render_points_batched(std::uint32_t count) const
{
  glBindVertexArray(vao_);
  glMultiDrawArraysIndirect(GL_POINTS, 0, static_cast<GLint>(count), 0);
}


auto apeiron::opengl::Meshset::render_stats(std::uint32_t index) const -> engine::Render_stats
{
  if (auto entry = entry_at(index); entry) {
    return {1, entry->vertex_count / 3};
  }

  return {};
}


auto apeiron::opengl::Meshset::render_stats(std::uint32_t start, std::uint32_t count) const
    -> engine::Render_stats
{
  if (auto range = vertex_range(start, count); range) {
    return {1, range->vertex_count / 3};
  }

  return {};
}


using apeiron::engine::Vertex;
using apeiron::engine::Vertex_simple;
using apeiron::engine::Vertex_normal;
using apeiron::engine::Vertex_color;
using apeiron::engine::Vertex_texcoords;
using apeiron::engine::Vertex_normal_color;
using apeiron::engine::Vertex_normal_texcoords;
using apeiron::engine::Vertex_index;
using apeiron::opengl::Usage_hint;


namespace apeiron::opengl {


template void Meshset::init(const std::vector<Vertex>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_simple>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_color>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_texcoords>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal_color>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal_texcoords>&, std::vector<Meshset_entry>&&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_index>&, std::vector<Meshset_entry>&&, Usage_hint);

template void Meshset::init(const std::vector<Vertex>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_simple>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_color>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_texcoords>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal_color>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_normal_texcoords>&, const std::vector<Meshset_entry>&, Usage_hint);
template void Meshset::init(const std::vector<Vertex_index>&, const std::vector<Meshset_entry>&, Usage_hint);

template void Meshset::update(const std::vector<Vertex>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_simple>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_normal>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_color>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_texcoords>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_normal_color>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_normal_texcoords>&, std::vector<Meshset_entry>&&);
template void Meshset::update(const std::vector<Vertex_index>&, std::vector<Meshset_entry>&&);

template void Meshset::update(const std::vector<Vertex>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_simple>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_normal>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_color>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_texcoords>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_normal_color>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_normal_texcoords>&, const std::vector<Meshset_entry>&);
template void Meshset::update(const std::vector<Vertex_index>&, const std::vector<Meshset_entry>&);


}  // namespace apeiron::opengl
