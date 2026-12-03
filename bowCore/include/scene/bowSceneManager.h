#pragma once
#include "bowCoreRequisites.h"
#include "bowModule.h"

namespace bowEngineSDK
{
class Scene;

class SceneManager : public Module <SceneManager>
{
 public:

  //BOW_CORE_EXPORT
  //static SceneManager& 
  //instance() {
  //  static SceneManager manager;
  //  return manager;
  //}

  BOW_CORE_EXPORT
  FORCEINLINE
  void
  setActiveScene(const SPtr<Scene>& scene) {
    m_activeScene = scene;
  }

  BOW_CORE_EXPORT
  FORCEINLINE
  SPtr<Scene>
  getActiveScene() const {
    return m_activeScene;
  }

 private:
   SceneManager() = default;

   SPtr<Scene> m_activeScene;

};
}/// name space bowEngineSDK
