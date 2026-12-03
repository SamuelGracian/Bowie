#include "bowModelComponent.h"

namespace bowEngineSDK
{

ModelComponent::ModelComponent() 
{}

SPtr<Model3D>
ModelComponent::getModel() const {
  return m_model;
}


}/// name space bowEngineSDK
