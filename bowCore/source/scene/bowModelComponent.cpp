#include "bowModelComponent.h"

namespace bowEngineSDK
{
const COMPONENT_TAG::E
ModelComponent::kComponentTag = COMPONENT_TAG::Model;

ModelComponent::ModelComponent() 
  : Component(kComponentTag)
{}

SPtr<Model3D>
ModelComponent::getModel() const {
  return m_model;
}
}/// name space bowEngineSDK
