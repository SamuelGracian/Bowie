/************************************************************************/
/**
 * @file bowBoundingBoxComponent.h
 * @author Samuel G
 * @date 05/12/2026
 * @brief
 * class containing the bounding box component,
 *  which is used to create a bounding box for an actor.
 */
 /*************************************************************************/

#pragma once 

#include "bowComponent.h"
#include "bowCube.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class Vector3;

class BOW_CORE_EXPORT BoundingBoxComponent : public Component
{
 public:

  /**
  * @brief
  *  Default constructor.
  */
  BoundingBoxComponent();
 
  /*
  * @brief
  *  Resize the bounding box from a vector of vertices.
  * @param vertices: vector of vertices to resize the bounding box.
  * @return none
  */
  void
  resizeFromVertices(const Vector<ModelVertex>& vertices);

  /**
  * @brief
  *  Get the bounding box from the component.
  * @param none
  * @return AAB: axis aligned bounding box.
  */
  FORCEINLINE
  const AAB&
  getBox() const {
    return m_boundingBox;
  }

  /**
  * @brief
  *  Get the center of the bounding box.
  * @param none
  * @return Vector3: center of the bounding box.
  */
  FORCEINLINE
  Vector3
  getCenter() const {
    return m_boundingBox.getCenter();
  }

  /**
  * @brief
  *  Get the size of the bounding box.
  * @param none
  * @return Vector3: size of the bounding box.
  */
  FORCEINLINE
  Vector3
  getSize() const {
    return m_boundingBox.getSize();
  }

  //void
  //update(float deltaTime) override;

  BOW_COMPONENT_TAG(COMPONENT_TAG::BoundingBox);

 protected:
  AAB m_boundingBox;
};

}/// name space bowEngineSDK
