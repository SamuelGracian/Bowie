#include "bowScene.h"

namespace bowEngineSDK
{
SPtr<Actor>
Scene::createActor() {
  auto actor = makeShared<Actor>();
  m_rootActors.push_back(actor);
  return actor;
}

}/// name space bowEngineSDK
