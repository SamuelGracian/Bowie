#pragma once 

#include "bowComponent.h"
#include "bowCube.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class Vector3;

class BOW_CORE_EXPORT BoundingBoxComponent : public Component
{
 public:
  BoundingBoxComponent();
 
  void
  resizeFromVertices(const Vector<ModelVertex>& vertices);

  FORCEINLINE
  const AAB&
  getBox() const {
    return m_boundingBox;
  }

  FORCEINLINE
  Vector3
  getCenter() const {
    return m_boundingBox.getCenter();
  }

  FORCEINLINE
  Vector3
  getSize() const {
    return m_boundingBox.getSize();
  }

  //void
  //update(float deltaTime) override;

  BOW_COMPONENT_TAG(COMPONENT_TAG::BoundingBox);

 protected:
  AAB m_boundingBox;
};

}/// name space bowEngineSDK
