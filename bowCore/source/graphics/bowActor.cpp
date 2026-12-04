#include "bowActor.h"

#include <memory>
#include <utility>

#include "bowComponent.h"
#include "bowModelComponent.h"
#include "bowBoundingBoxComponent.h"
#include "bowTransformComponent.h"

namespace bowEngineSDK
{
Matrix4
Actor::getTransformMatrix() const {
  return Matrix4::IDENTITY *
    Matrix4::fromScaleVector(m_transform.getScale()) *
    m_transform.getRotation() *
    Matrix4::fromTranslationVector(m_transform.getPosition());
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
Actor::setTransform(Vector3& position, Vector3& scale) {
  m_transform = Transform(position,scale);
}


} /// name space bowEngineSDK
