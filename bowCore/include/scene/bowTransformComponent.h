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

private:
  static const COMPONENT_TAG::E kComponentTag;

  Vector3 m_position;
  Vector3 m_scale;
  //Matrix4 m_rotation;
};
}/// name space bowEngineSDK
