#include "bowTransform.h"

#include "bowVector3.h"
#include "bowMatrix.h"

namespace bowEngineSDK
{

Transform::Transform()
  :m_position(Vector3::ZERO),
   m_scale(Vector3(1.0f, 1.0f, 1.0f)),
   m_rotation(Matrix4::IDENTITY)
{}

Transform::Transform(const Vector3& position, const Vector3& scale)
  :m_position(position),
   m_scale(scale),
   m_rotation(Matrix4::IDENTITY)
{}

}/// name space bowEngineSDK
