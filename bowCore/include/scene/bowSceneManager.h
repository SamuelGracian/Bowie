/************************************************************************/
/**
 * @file bowSceneManager.h
 * @author Samuel G
 * @date 07/12/2026
 * @brief
 * Class containing the scene manager, which is used to manage the active scene.
 */
 /*************************************************************************/

#pragma once
#include "bowCoreRequisites.h"
#include "bowModule.h"

namespace bowEngineSDK
{
class Scene;

class SceneManager : public Module<SceneManager>
{
 public:

  /**
  * @brief
  *  Sets the active scene.
  * @param scene: shared pointer to the scene to be set as active.
  * @return none
  */
  FORCEINLINE
  void
  setActiveScene(const SPtr<Scene>& scene) {
    m_activeScene = scene;
  }

  /**
  * @brief
  *  Gets the active scene.
  * @param none
  * @return SPtr<Scene>: shared pointer to the active scene.
  */
  FORCEINLINE
  SPtr<Scene>
  getActiveScene() const {
    return m_activeScene;
  }

 private:
  friend class Module<SceneManager>;

  /*
  * @brief
  *  Default constructor.
  */
  SceneManager() = default;

  SPtr<Scene> m_activeScene;
};
}/// name space bowEngineSDK

