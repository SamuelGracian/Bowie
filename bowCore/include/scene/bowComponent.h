#pragma once 

#include "bowCoreRequisites.h"

namespace bowEngineSDK
{
namespace COMPONENT_TAG
{
enum E
{
  Model = 0,
  Texture = 1
};
} /// name space COMPONENT_TAG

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
