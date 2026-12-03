#pragma once 

#include "bowComponent.h"
#include "bowCube.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class Vector3;

class BOW_CORE_EXPORT BoundingBox : public Component
{
 public:
  BoundingBox();

  NODISCARD
  bool
  CreateBoundingBox(const Vector<ModelVertex>& vertices);

  FORCEINLINE
  AAB
  getBox() const {
  return m_boundingBox;
  }

  Vector3
  getCenter() const;

  FORCEINLINE
  Vector3
  getSize() const;

  virtual
  COMPONENT_TAG::E
  getTag()const override;

private:
  bool
  setBoxIndices(const Vector<ModelVertex>& vertices);

 protected:
   static const COMPONENT_TAG::E kcomponentTag;
   AAB m_boundingBox;
   Vector<ModelVertex> m_vertices;
};

}/// name space bowEngineSDK
