/************************************************************************/
/**
 * @file bowModelComponent.h
 * @author Samuel G
 * @date 05/12/2026
 * @brief
 * Class containing the model component
 */
 /*************************************************************************/

#pragma once 

#include "bowComponent.h"
#include "bowModel.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{
class BOW_CORE_EXPORT ModelComponent : public Component
{
 public:

  /**
  * @brief
  *  Default constructor, sets the tag as a model component.
  */
  ModelComponent();
  
  /**
  * @brief
  *  Sets the model member.
  * @param _model3D: shared pointer to a model.
  * @return true if the set of the model was correctly.
  */
  FORCEINLINE
  bool 
  setModel(const SPtr<Model3D>& _model3D) {
    if (!_model3D || !_model3D->isValid()) {
      BOW_LOG_ERROR("invalid model" << std::endl);
      return false;
    }
    m_model = _model3D;
    return true;
  }

  /**
  * @brief
  *  Gets the 3D model.
  * @param none.
  * @return Shared ptr to the model.
  */
  SPtr<Model3D>
  getModel() const;

  /**
  * @brief
  *  Get the vertex of the model.
  * @param none.
  * @return SPtr<ModelVertex>: shared pointer to the model vertex.
  */
  FORCEINLINE
  Vector<ModelVertex>
  getModelVertex() const {
    return m_model->getVertices();
  }

  /**
  * @brief
  *  Get the index buffer of the model.
  * @param none.
  * @return SPtr<IndexBuffer>: shared pointer to the index buffer.
  */
  FORCEINLINE
  SPtr<IndexBuffer>
  getIndexBuffer()const {
    return m_model->getIndexBuffer();
  }

  /**
  * @brief
  *  Get the vertex buffer of the model.
  * @param none.
  * @return SPtr<VertexBuffer>: shared pointer to the vertex buffer.
  */
  FORCEINLINE
  SPtr<VertexBuffer>
  getVertexBuffer() {
    return m_model->getVertexBuffer();
  }

  BOW_COMPONENT_TAG(COMPONENT_TAG::Model);

private:
  SPtr<Model3D> m_model;
};
}/// name space bowEngineSDK
