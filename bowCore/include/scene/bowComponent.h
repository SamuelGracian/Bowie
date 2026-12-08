#pragma once 

#include "bowCoreRequisites.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{

namespace COMPONENT_TAG
{
enum E
{
  Model = 0,
  Texture = 1,
  BoundingBox = 2,
};
} /// name space COMPONENT_TAG

class BOW_CORE_EXPORT Component
{
 public:

  Component() = default;

  virtual ~Component() = default;

  virtual
  COMPONENT_TAG::E
  getTag() const = 0;

  virtual
  void
  update(float deltaTime) {
    (void)deltaTime;
  }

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
