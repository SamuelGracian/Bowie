#pragma once 

#include <memory>

#include "bowCoreRequisites.h"
#include "bowMaterial.h"
#include "bowMatrix.h"
#include "bowModel.h"
#include "bowVector3.h"

namespace bowEngineSDK
{

struct Transform
{
  Vector3 position;
  Vector3 scale;
  Matrix4 rotation;
};

class Component;
class ModelComponent;
class material;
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

  BOW_CORE_EXPORT
  Matrix4
  getTransformMatrix() const;

  BOW_CORE_EXPORT
  Matrix4
  getWorldTransformAsMatrix() const;

  BOW_CORE_EXPORT
  void
  addChild(const SPtr<Actor>& child);

  BOW_CORE_EXPORT
  bool
  setModelComponent(UPtr<ModelComponent> newComponent);

  BOW_CORE_EXPORT
  bool
  setMaterialComponent(UPtr<Material> material);

  BOW_CORE_EXPORT
  bool
  setTexture(MATERIAL_TEXTURES::E type, SPtr<Texture2D> texture);

  BOW_CORE_EXPORT
  bool
  setBoundingBoxComp(UPtr<BoundingBox> box);

  template <typename Component_Type>
  bool 
  hasComponent() const {
    static_assert(std::is_base_of_v<Component, Component_Type>,
                  "Object needs to be a component");

    for (const auto& component : m_components) {

      if (component && component->getTag() == Component_Type::kComponentTag) {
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
  Material m_material; /// material component
};
}/// name space bowEngineSDK
