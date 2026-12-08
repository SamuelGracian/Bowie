#include "bowScene.h"

namespace bowEngineSDK
{
SPtr<Actor>
Scene::createActor() {
  auto actor = makeShared<Actor>();
  m_rootActors.push_back(actor);
  return actor;
}

void
Scene::update(float detaTime) {
  for (const auto& actor : m_rootActors) {
    if (actor) {
      actor->update(detaTime);
    }
  }
}

}/// name space bowEngineSDK
