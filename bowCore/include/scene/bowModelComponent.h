#pragma once 

#include "bowComponent.h"
#include "bowModel.h"

namespace bowEngineSDK
{
class BOW_CORE_EXPORT ModelComponent : public Component
{
 public:

  ModelComponent() = default;

  FORCEINLINE
  bool 
  setModel(const SPtr<Model3D>& _model3D) {
    if (!_model3D->isValid()) {
      BOW_LOG_ERROR("invalid model" << std::endl);
      return false;
    }
    m_model = _model3D;
    return true;
  }

  FORCEINLINE
  SPtr<Model3D>
  getModel() const {
    return m_model;
  }

private:
  SPtr<Model3D> m_model;
};
}/// name space bowEngineSDK
