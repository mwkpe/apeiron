#ifndef APEIRON_ENGINE_RENDER_STATS_H
#define APEIRON_ENGINE_RENDER_STATS_H


#include <cstdint>


namespace apeiron::engine {


struct Render_stats
{
  std::uint32_t draw_calls = 0;
  std::uint32_t triangles = 0;
};


constexpr Render_stats& operator+=(Render_stats& lhs, const Render_stats& rhs)
{
  lhs.draw_calls += rhs.draw_calls;
  lhs.triangles += rhs.triangles;
  return lhs;
}


constexpr Render_stats operator+(Render_stats lhs, const Render_stats& rhs)
{
  return lhs += rhs;
}


}  // namespace apeiron::engine


#endif  // APEIRON_ENGINE_RENDER_STATS_H
