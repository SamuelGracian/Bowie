#pragma once

#include "bowComponent.h"
#include "bowMatrix.h"
#include "bowSceneGenerals.h"
#include "bowVector3.h"

namespace bowEngineSDK
{
class Vector3;
class Matrix4;

class BOW_CORE_EXPORT Transform 
{
public:

  /**
  * @brief
  *  Default constructor.
  *  Sets position on 0,0,0, scale 1,1,1, and rotation as a Identity matrix.
  */
  Transform();

  /**
  * @brief
  *  Constructor
  * @param position: position to set the actor.
  * @param scale: Scale to set the actor.
  * TO DO: Change the operations to add rotation.
  */
  Transform(const Vector3& position, const Vector3& scale);

  /**
  * @brief
  *  get the current position of the actor.
  * @param none
  * @return Vector3 with the position of the actor.
  */
  FORCEINLINE
  Vector3
  getPosition() const {
    return m_position;
  }

  /**
  * @brief
  *  Sets a new position for the actor., without changing the whole transform.
  * @param position: new position for the actor.
  * @return none.
  */
  void
  setPosition(const Vector3& position) {
    m_position = position;
  }

  /**
  * @brief
  *  Get Scale of the actor.
  * @param none.
  * @return Vector3.
  */
  Vector3
  getScale() const {
    return m_scale;
  }

  /**
  * @brief
  *  Sets a new scale for the actor.
  * @param scale: New Vector3 for the scale
  * @return none
  */
  void
  setScale(const Vector3& scale) {
    m_scale = scale;
  }

  /**
  * @brief
  *  Get the current rotation of the actor.
  * @param none
  * @return Matrix4.
  */
  Matrix4
  getRotation() const {
    return m_rotation;
  }

private:

  Vector3 m_position;
  Vector3 m_scale;
  Matrix4 m_rotation;
};
}/// name space bowEngineSDK
