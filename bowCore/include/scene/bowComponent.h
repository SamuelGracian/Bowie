/************************************************************************/
/**
 * @file bowComponent.h
 * @author Samuel G
 * @date 05/12/2026
 * @brief
 * class containing the base component class,
 * which is used to create components for actors.
 */
 /*************************************************************************/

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

  /**
  * @brief
  *  Default constructor.
  */
  Component() = default;

  /**
  * @brief
  *  Default destructor.
  */
  virtual ~Component() = default;

  /**
  * @brief
  *  Get the tag of the component.
  * @param none.
  * @return COMPONENT_TAG::E: tag of the component.
  */
  virtual
  COMPONENT_TAG::E
  getTag() const = 0;

  /**
  * @brief
  *  Update the component.
  * @param deltaTime: time since last update.
  * @return none
  */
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
