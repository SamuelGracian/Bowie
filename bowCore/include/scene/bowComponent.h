#pragma once 

#include "bowCoreRequisites.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{

class BOW_CORE_EXPORT Component
{
 public:

  Component() = default;

  virtual ~Component() = default;


  virtual
  COMPONENT_TAG::E
  getTag() const = 0;

#define BOW_COMPONENT_TAG(ComponentEnum) \
  static COMPONENT_TAG::E   \
  componentTag() {          \
    return  ComponentEnum;  \
  }                         \
  FORCEINLINE               \
  COMPONENT_TAG::E          \
  getTag() const override { \
    return ComponentEnum;   \
  }

};
}/// name space bowEngineSDK
