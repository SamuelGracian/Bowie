#include "bowBoundingBoxComponent.h"

#include "bowVector3.h"

namespace bowEngineSDK
{
const COMPONENT_TAG::E
BoundingBox::kcomponentTag = COMPONENT_TAG::BoundingBox;

BoundingBox::BoundingBox()
  :Component(kcomponentTag)
{}

bool BoundingBox::setBoxIndices(const Vector<ModelVertex>&vertices) {
  if (vertices.empty()) {
    BOW_LOG_ERROR("Invalid vector: empty" << std::endl);
    return false;
  }
  m_vertices = vertices;
  return true;
}

bool
BoundingBox::CreateBoundingBox(const Vector<ModelVertex>& vertices) {
  
  if (setBoxIndices(vertices)) {

    for (const ModelVertex& vertex : m_vertices) {
      m_boundingBox.growthByPoint({ vertex.position.x,
                                    vertex.position.y,
                                    vertex.position.z });
    }
    return true;
  }
  return false;
}

Vector3
BoundingBox::getCenter()const {
  return m_boundingBox.getCenter();
}

Vector3
BoundingBox::getSize()const {
  return m_boundingBox.getSize();
}

COMPONENT_TAG::E
BoundingBox::getTag()const {
  return m_tag;
}

}/// name space bowEngineSDK
