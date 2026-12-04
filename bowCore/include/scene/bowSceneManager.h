#pragma once
#include "bowCoreRequisites.h"
#include "bowModule.h"

namespace bowEngineSDK
{
class Scene;

class SceneManager : public Module <SceneManager>
{
 public:

  FORCEINLINE
  void
  setActiveScene(const SPtr<Scene>& scene) {
    m_activeScene = scene;
  }

  FORCEINLINE
  SPtr<Scene>
  getActiveScene() const {
    return m_activeScene;
  }

 private:
   friend class Module<SceneManager>;

   SceneManager() = default;

   SPtr<Scene> m_activeScene;

};
}/// name space bowEngineSDK
