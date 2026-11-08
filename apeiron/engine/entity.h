#ifndef APEIRON_ENGINE_ENTITY_H
#define APEIRON_ENGINE_ENTITY_H


#include "apeiron/engine/render_stats.h"
#include "apeiron/engine/transform.h"


namespace apeiron::engine {


class Entity
{
public:
  Entity() = default;
  virtual ~Entity() = default;
  virtual void render() const {}
  [[nodiscard]] virtual Render_stats render_stats() const { return {}; }
  Transform& transform() { return transform_; }
  const Transform& transform() const { return transform_; }

private:
  engine::Transform transform_;
};


}  // namespace apeiron::engine


#endif  // APEIRON_ENGINE_ENTITY_H
