#include "bowBoundingBoxComponent.h"

#include "bowVector3.h"

namespace bowEngineSDK
{

BoundingBoxComponent::BoundingBoxComponent()
  :m_boundingBox(Vector3::ZERO,Vector3::ZERO)
{}

void
BoundingBoxComponent::resizeFromVertices(const Vector<ModelVertex>& vertices) {
    for (const ModelVertex& vertex : vertices) {
      m_boundingBox.growthByPoint({ vertex.position.x,
                                    vertex.position.y,
                                    vertex.position.z });
    }
}

}/// name space bowEngineSDK
