#include "bowActor.h"

#include "bowTransform.h"
#include "bowMatrix.h"

namespace bowEngineSDK
{
Matrix4
Actor::getTransformMatrix() const {
  const Matrix4 S = Matrix4::fromScaleVector(m_transform.getScale());
  const Matrix4 R = m_transform.getRotation();
  const Matrix4 T = Matrix4::fromTranslationVector(m_transform.getPosition());

  return  S * R * T;
}

Matrix4
Actor::getWorldTransformAsMatrix() const {
  Matrix4 matrixReturn = getTransformMatrix();
  if (m_parent) {
    matrixReturn *= m_parent->getWorldTransformAsMatrix();
  }
  return matrixReturn;
}

void 
Actor::addChild(const SPtr<Actor>& child) {
  m_children.push_back(child);
  child->m_parent = this;
}

void
Actor::setTransform(const Vector3& position, const Vector3& scale) {
  m_transform.setPosition(position);
  m_transform.setScale(scale);
}
} /// name space bowEngineSDK
