#pragma once
#include "bowCoreRequisites.h"
#include "bowActor.h"

namespace bowEngineSDK
{
class Component;

class Scene
{
 public:

  Scene() = default;
  ~Scene() = default;

  Scene(const Scene&) = delete;

  SPtr<Actor>
  createActor();
  
  /**
  * @brief
  *  Add the root actors to the scene
  * @param actor: Sptr to a root actor.
  * @return none.
  */
  FORCEINLINE
  void
  addRootActor(const SPtr<Actor>& actor){
    if (actor) {
      m_rootActors.push_back(actor);
   }
  }

  /*
  * @brief
  *  Get the vector of the current root actor on the scene.
  * @param none
  * @return Vector of all the actors on scene.
  */
  FORCEINLINE
  const Vector<SPtr<Actor>>&
  getRootActors()const{
    return m_rootActors;
  }

  /*
  * @brief
  *  Get all the actors on scene that have a component.
  * @param none
  * @return Vector with all the root actors with any type of component.
  */
  template<typename ComponentType>
  Vector<SPtr<Actor>>
  getActorWithComponents() const {
    static_assert(std::is_base_of_v<Component, ComponentType>,
                  "Component type has to be a component");
    
    Vector<SPtr<Actor>> result;

    for (const auto& rootActor : m_rootActors) {
      collectActorsWithComponent<ComponentType>(rootActor, result);
    }
    return result;
  }

 private:

  template<typename ComponentType>
  void
  collectActorsWithComponent(const SPtr<Actor>& actor,
                             Vector<SPtr<Actor>>& result) {
    if (!actor) {
      BOW_LOG_ERROR("Invalid actor" << std::endl);
      return;
    }

    if (actor->hasComponent<ComponentType>()) {
      result.push_back(actor);
    }
  }

 private:
   Vector <SPtr<Actor>> m_rootActors;
};

}/// name space bowEngineSDK
