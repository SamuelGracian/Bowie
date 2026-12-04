#include "bowTransform.h"

#include "bowVector3.h"
#include "bowMatrix.h"

namespace bowEngineSDK
{

Transform::Transform()
  : m_position(Vector3::ZERO),
    m_scale(Vector3::ZERO),
    m_rotation(Matrix4::ZERO)
{}

Transform::Transform(Vector3& position, Vector3& scale)
  :m_position(position),
   m_scale(scale),
   m_rotation(Matrix4::ZERO)
{}

}/// name space bowEngineSDK
