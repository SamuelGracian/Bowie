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
  if (!child) {
    BOW_LOG_ERROR("nullptr to child actor.");
    return;
  }
  m_children.push_back(child);
  child->m_parent = this;
}

void
Actor::setTransform(const Vector3& position, const Vector3& scale) {
  m_transform.setPosition(position);
  m_transform.setScale(scale);
  markDirty();
}

void
Actor::update(float deltaTime) {
  if (deltaTime < 0.0f) {
    BOW_LOG_ERROR("Invalid delta time less than 0.");
    return;
  }

  if (dirty) {
    updateWordlTransform();
  }

  for (const auto& component : m_components) {
    if (component) {
      component->update(deltaTime);
    }
  }

  for (const auto& child : m_children) {
    if (child) {
      child->update(deltaTime);
    }
  }
}

void
Actor::markDirty() {
  if (dirty) {
    return;
  }
  dirty = true;
  
  for (const auto& child : m_children) {
    if (child) {
      child->markDirty();
    }
  }
}

void
Actor::updateWordlTransform() {

  const Matrix4 localTransform = getTransformMatrix();

  if (m_parent) {
    m_worldTransform =
      localTransform * m_parent->getWorldTransformAsMatrix();
  }
  else {
    m_worldTransform = localTransform;
  }
  dirty = false;
}
} /// name space bowEngineSDK
