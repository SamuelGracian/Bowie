#pragma once 

#include "bowCoreRequisites.h"
#include "bowMaterial.h"
#include "bowMatrix.h"
#include "bowModel.h"
#include "bowSceneGenerals.h"
#include "bowTransformComponent.h"
#include "bowVector3.h"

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
  *  Adds a model component to the Components vector.
  * @param: newComponent: unique ptr to a model component
  * @return: bool returns true if the set was made correctly.
  */
  BOW_CORE_EXPORT
  bool
  setModelComponent(UPtr<ModelComponent> newComponent);

  /**
  * @brief
  *  Sets the material member.
  * @param _material: actors material.
  * @return: returns true if the material was set correctly.
  */
  BOW_CORE_EXPORT
  bool
  setMaterial(MaterialComponent& _material);

  /*
  * Adds a material component to the vector.
  */
  BOW_CORE_EXPORT
  bool
  setMaterialComponent(UPtr<MaterialComponent> material);

  /*
  * Sets the textures of the material
  */
  BOW_CORE_EXPORT
  bool
  setTexture(MATERIAL_TEXTURES::E type, SPtr<Texture2D> texture);

  BOW_CORE_EXPORT
  bool
  setBoundingBoxComp(UPtr<BoundingBox> box);

  BOW_CORE_EXPORT
  ModelComponent*
  getModelComponent() const;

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
  friend class Actor;
  Vector<UPtr<Component>> m_components;
  Vector<SPtr<Actor>> m_children;
  Actor* m_parent = nullptr; /// nullptr = child of scene graph.
  Transform m_transform;
  MaterialComponent m_material; /// material component
};
}/// name space bowEngineSDK
