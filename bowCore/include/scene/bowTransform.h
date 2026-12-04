#pragma once

#include "bowComponent.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class Vector3;
class Matrix4;

class BOW_CORE_EXPORT Transform 
{
public:

  Transform();

  Transform(Vector3& position, Vector3& scale);

  FORCEINLINE
  Vector3
  getPosition() const {
    return m_position;
  }

  void
  setPosition(Vector3& position) {
    m_position = position;
  }

  Vector3
  getScale() const {
    return m_scale;
  }

  void
  setScale(const Vector3& scale) {
    m_scale = scale;
  }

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
