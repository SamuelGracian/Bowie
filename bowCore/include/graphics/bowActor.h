#pragma once 

#include "bowCoreRequisites.h"
#include "bowTransformComponent.h"

namespace bowEngineSDK
{

class Component;
class ModelComponent;
class MaterialComponent;
class BoundingBox;

class  Actor
{
 public :



  /**
  * @brief
  *  gets the transform matrix from the actor.
  * @param none
  * @return Matrix4.
  */
  BOW_CORE_EXPORT
  Matrix4
  getTransformMatrix() const;


  BOW_CORE_EXPORT
  Matrix4
  getWorldTransformAsMatrix() const;

  /**
  * @brief
  * Adds a child to the actor
  * @param: child, shared pointer to another actor to be the child.
  * @return: none 
  */
  BOW_CORE_EXPORT
  void
  addChild(const SPtr<Actor>& child);


  BOW_CORE_EXPORT
  const MaterialComponent&
  getMaterial()const;

  BOW_CORE_EXPORT
  void
  setTransform(Vector3& position, Vector3& scale);

  const Vector<SPtr<Actor>>
  getChildren() const {
    return m_children;
  }

  template <typename ComponentType>
  bool 
  hasComponent() const {
    static_assert(std::is_base_of_v<Component, ComponentType>,
                  "Object needs to be a component");

    for (const auto& component : m_components) {

      if (component && component->getTag() == ComponentType::componentTag()) {
        return true;
      }
    }
    return false;
  }

 private:
  /**
  * @brief
  *  Default constructor.
  */
  BOW_CORE_EXPORT
  Actor() = default;

 private:
  friend class Actor;
  Vector<UPtr<Component>> m_components;
  Vector<SPtr<Actor>> m_children;
  Actor* m_parent = nullptr; /// nullptr = child of scene graph.
  Transform m_transform;
};
}/// name space bowEngineSDK
