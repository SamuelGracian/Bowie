#pragma once
#include "bowComponent.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class Vector3;
class Matrix4;

class BOW_CORE_EXPORT Transform : public Component
{
public:

  Transform();

  Transform(Vector3& position, Vector3& scale);

  
  Vector3
  getPosition()const;

  
  void
  setPosition(Vector3& position);

  Vector3
  getScale()const;

  void
  setScale(Vector3& scale);

  Matrix4
  getRotation()const;

  virtual
  COMPONENT_TAG::E
  getTag()const override;

private:
  static const COMPONENT_TAG::E kComponentTag;

  Vector3 m_position;
  Vector3 m_scale;
  Matrix4 m_rotation;
};
}/// name space bowEngineSDK
