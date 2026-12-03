#include "bowTransformComponent.h"

#include "bowVector3.h"
#include "bowMatrix.h"

namespace bowEngineSDK
{

Transform::Transform()
 {
  m_position = Vector3(0.0f, 0.0f, 0.0f);
  m_scale = Vector3(0.0f, 0.0f, 0.0f);
  m_rotation = Matrix4::ZERO;
}

Transform::Transform(Vector3& position, Vector3& scale)
  :m_position(position),
   m_scale(scale),
   m_rotation(Matrix4::ZERO)
{}

}/// name space bowEngineSDK
