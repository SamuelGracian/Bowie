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
  m_rotation = Matrix4::ZERO;
}

Transform::Transform(Vector3& position, Vector3& scale)
  :Component(kComponentTag),
   m_position(position),
   m_scale(scale),
   m_rotation(Matrix4::ZERO)
{}

Vector3
Transform::getPosition()const {
  return m_position;
}

void
Transform::setPosition(Vector3& position) {
  m_position = position;
}

Vector3
Transform::getScale()const {
  return m_scale;
}

void
Transform::setScale(Vector3& scale) {
  m_scale = scale;
}

Matrix4
Transform::getRotation()const {
  return m_rotation;
}

COMPONENT_TAG::E
Transform::getTag() const {
  return m_tag;
}

}/// name space bowEngineSDK
