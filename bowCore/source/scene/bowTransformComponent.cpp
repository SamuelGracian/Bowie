#include "bowTransformComponent.h"

#include "bowVector3.h"
#include "bowMatrix.h"

namespace bowEngineSDK
{
const COMPONENT_TAG::E
Transform::kComponentTag = COMPONENT_TAG::Transform;


Transform::Transform()
  :Component(kComponentTag) {
  m_position = Vector3(0.0f, 0.0f, 0.0f);
  m_scale = Vector3(0.0f, 0.0f, 0.0f);
}

Transform::Transform(Vector3& position, Vector3& scale)
  :Component(kComponentTag),
   m_position(position),
   m_scale(scale)
{}

}/// name space bowEngineSDK
