#pragma once 

#include "bowCoreRequisites.h"
#include "bowTransform.h"

namespace bowEngineSDK
{

class Component;

class Actor
{
public:

  /**
  * @brief
  *  Default constructor.
  */
  BOW_CORE_EXPORT
  Actor() = default;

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
  Vector3
  getPosition() const {
    return m_transform.getPosition();
  }

  BOW_CORE_EXPORT
  Vector3
  getScale()const {
    return m_transform.getScale();
  }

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
  
  /*
  * @brief
  *  Sets the actor transform.
  * @param position: new position for the actor, scale: new scale.
  * @return none.
  */
  BOW_CORE_EXPORT
  void
  setTransform(const Vector3& position, const Vector3& scale);

  /**
  * @brief
  *  Get all the children from this actor.
  * @param none.
  * @return Vector wit all the children.
  */
  const Vector<SPtr<Actor>>
  getChildren() const {
    return m_children;
  }

  /**
  * @brief
  *  Check if the actor has X type of component.
  * @param <ComponentType> component to check.
  * @return Returns true, if the actor has X component.
  */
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

  /**
  * @brief
  *  Create a component and adds it to the components vector.
  * @param <ComponentType> new component to create.
  * @return ComponentType*: pointer to the created component.
  */
  template <typename ComponentType>
  ComponentType*
  createComponent() {
    static_assert(std::is_base_of_v<Component, ComponentType>,
                  "Object needs to be a component");

    m_components.push_back(std::make_unique<ComponentType>());

    return static_cast<ComponentType*>(m_components.back().get());
  }

  /**
  * @brief
  *  Gets X component if its on the components vector.
  * @param <ComponentType> component to be searched in the vector.
  * @return ComponetType* Pointer to the actors component.
  */
  template<typename ComponentType>
  ComponentType*
  getComponent() {
    static_assert(std::is_base_of_v<Component, ComponentType>,
                  "Object needs to be a component");

    for (const auto& component : m_components) {
      if (component && component->getTag() == ComponentType::componentTag()) {

        return static_cast<ComponentType*>(component.get());
      }
    }
    /// To do: Change to warning
    BOW_LOG_ERROR("Actor with no component \n");
    return nullptr;
  }

  void
  update(float deltaTime);

  void
  markDirty();

 private:
  friend class Actor;
  friend class Scene;

  void
  updateWordlTransform();

 private:
  Vector<UPtr<Component>> m_components;
  Vector<SPtr<Actor>> m_children;

  Actor* m_parent = nullptr; /// nullptr = child of scene graph.
  Transform m_transform;
  
  Matrix4 m_worldTransform = Matrix4::IDENTITY;
  bool dirty = true;
};
}/// name space bowEngineSDK
