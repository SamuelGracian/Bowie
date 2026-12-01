#pragma once 

#include "bowCoreRequisites.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{

class BOW_CORE_EXPORT Component
{
 public:

   Component() = default;

   explicit Component(COMPONENT_TAG::E tag)
     : m_tag(tag)
   {}

  ~Component() = default;

  FORCEINLINE
  int
  getTag()const {
    return m_tag;
  }

protected:
  COMPONENT_TAG::E m_tag;
};
}/// name space bowEngineSDK
