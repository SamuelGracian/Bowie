#include "bowActor.h"

#include <memory>
#include <utility>

#include "bowComponent.h"
#include "bowModelComponent.h"
#include "bowBoundingBoxComponent.h"
#include "bowTransformComponent.h"

namespace bowEngineSDK
{
Matrix4
Actor::getTransformMatrix() const {
  return Matrix4::IDENTITY *
    Matrix4::fromScaleVector(m_transform.getScale()) *
    m_transform.getRotation() *
    Matrix4::fromTranslationVector(m_transform.getPosition());
}

Matrix4
Actor::getWorldTransformAsMatrix() const {
  Matrix4 matrixReturn = getTransformMatrix();
  if (m_parent) {
    matrixReturn *= m_parent->getWorldTransformAsMatrix();
  }
  return matrixReturn;
}
void 
Actor::addChild(const SPtr<Actor>& child) {
  m_children.push_back(child);
  child->m_parent = this;
}

bool
Actor::setModelComponent(UPtr<ModelComponent> newComponent) {
  if (newComponent == nullptr) {
    BOW_LOG_ERROR("Invalid pointer component" << std::endl);
    return false;
  }
  m_components.push_back(std::move(newComponent));
  return true;
}

bool
Actor::setMaterial(MaterialComponent& _material) {
  if (!_material.isValid()) {
    BOW_LOG_ERROR("Null material" << std::endl);
    return false;
  }
  m_material = _material;
  
  UPtr<MaterialComponent> uptrMaterial = std::make_unique<MaterialComponent>(_material);

  return true;
}

bool
Actor::setMaterialComponent(UPtr<MaterialComponent> _material)
{
  if (_material == nullptr){
    BOW_LOG_ERROR("Invalid material" <<std::endl);
    return false;
  }
  m_components.push_back(std::move(_material));
  return true;
}

bool 
Actor::setTexture(MATERIAL_TEXTURES::E type, SPtr<Texture2D> texture)
{
  if (texture == nullptr){
    BOW_LOG_ERROR("invalid texture" << std::endl);
    return false;
  }
  m_material.setTexture(type,texture);
  return true;
}

ModelComponent*
Actor::getModelComponent() const {
  for (auto const& component : m_components) {
    if (component && component->getTag() == ModelComponent::componentTag()) {
      return static_cast<ModelComponent*>(component.get());
    }
  }
  return nullptr;
}

const MaterialComponent&
Actor::getMaterial()const {
  return m_material;
}

void
Actor::setTransform(Vector3& position, Vector3& scale) {
  m_transform = TransformComponent(position,scale);
}

bool 
Actor::setBoundingBoxComp(UPtr<BoundingBox> box) {
  if (box == nullptr) {
    BOW_LOG_ERROR("Invalid box pointer" << std::endl);
    return false;
  }
  m_components.push_back(std::move(box));
  return true;
}

} /// name space bowEngineSDK
