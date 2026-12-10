/************************************************************************/
/**
 * @file bowScene.h
 * @author Samuel G
 * @date 06/12/2026
 * @brief
 * Class containing the scene object, which is the base of the scene graph.
 */
 /*************************************************************************/

#pragma once

#include "bowCoreRequisites.h"
#include "bowActor.h"

namespace bowEngineSDK
{
class Component;

class BOW_CORE_EXPORT Scene
{
 public:

  /**
  * @brief
  *  Default constructor.
  */
  Scene() = default;

  /**
  * @brief
  *  Default destructor.
  */
  ~Scene() = default;

  /**
  * @brief
  *  Scene copy constructor and assignment operator are deleted to prevent copying.
  */
  Scene(const Scene&) = delete;

  /*
  * @brief
  *  Operator* is deleted to prevent copying.
  */
  Scene& operator*(const Scene&) = delete;

  /**
  * @brief
  *  Create an actor object, and adds it to the root.
  * @param none
  * @return SPtr to a new actor.
  */
  SPtr<Actor>
  createActor();

  /*
  * @brief
  *  Get the vector of the current root actor on the scene.
  * @param none
  * @return Vector of all the actors on scene.
  */
  FORCEINLINE
  const Vector<SPtr<Actor>>&
  getRootActors() const {
    return m_rootActors;
  }

  /**
  * @brief
  *  Update all the actors on the scene.
  * @param deltaTime: time since last update.
  * @return none
  */
  void
  update(float deltaTime);

  /*
  * @brief
  *  Get all the actors on scene that have a component.
  * @param none
  * @return Vector with all the root actors with any type of component.
  */
  template<typename ComponentType>
  Vector<SPtr<Actor>>
  getActorsWithComponent() const {
    static_assert(std::is_base_of_v<Component, ComponentType>,
                  "Component type has to be a component");
    
    Vector<SPtr<Actor>> result;

    for (const SPtr<Actor>& rootActor : m_rootActors) {
      collectActorsWithComponent<ComponentType>(rootActor, result);
    }
    return result;
  }

 private:

  /**
  * @brief
  *  Loop through the actor and its children to find,
  *   all actors with a specific component type.
  * @param actor: actor to check for the component type.
  * @param result: vector to store the actors with the component type.
  * @return none
  */
  template<typename ComponentType>
  void
  collectActorsWithComponent(const SPtr<Actor>& actor,
                             Vector<SPtr<Actor>>& result) const {
    if (!actor) {
      BOW_LOG_ERROR("Invalid actor" << std::endl);
      return;
    }

    for (const SPtr<Actor>& child : actor->getChildren()) {
      collectActorsWithComponent<ComponentType>(child, result);
    }

    if (actor->hasComponent<ComponentType>()) {
      result.push_back(actor);
    }
  }

 private:
  Vector <SPtr<Actor>> m_rootActors;
};

}/// name space bowEngineSDK
