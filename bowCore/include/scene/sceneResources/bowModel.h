/************************************************************************/
/**
 * @file bow3Dmodel.h
 * @author Samuel G
 * @date 21/11/2026
 * @brief
 *  3D model class.
 */
 /*************************************************************************/
#pragma once 

#include "bowCoreRequisites.h"
#include "bowSceneGenerals.h"

namespace bowEngineSDK
{

class IndexBuffer;
class VertexBuffer;

class Model3D
{
 public:
  //**
  //* @brief 
  //*  Default constructor, sets everything as 0 or nullptr.
  //*/
   Model3D() = default;

  //**
  //* @brief
  //*  Default destructor
  //*/
  BOW_CORE_EXPORT
  ~Model3D();

  /**
  * @brief
  * Import the model using assimp
  * @praram
  * @return true if the model was imported correctly.
  */
  BOW_CORE_EXPORT
  bool
  load(const String& fileName);

  /**
  * @brief
  *  Checks if the model is valid, by checking the vertex,
  *  and indices aren't empty.
  * @param none
  * @return Returns true if the model is valid.
  */
  BOW_CORE_EXPORT
  bool
  isValid() const;

  /**
  * @brief
  *  Gets the size of the index vector.
  * @param none
  * @return size of the index vector.
  */
  BOW_CORE_EXPORT
  uint32
  getIndexCount() const;

  /**
  * @brief
  *  Gets the vertex of the model.
  * @param none
  * @return Vector with all the vertex.
  */
  const
  BOW_CORE_EXPORT
  Vector<ModelVertex>&
  getVertices() const;

  /*
  * @brief
  *  Create both buffers index, and vertex for the model.
  * @param none
  * @return True if both buffers were created successfully.
  */
  BOW_CORE_EXPORT
  bool
  createBuffers();

  /**
  * @brief
  *  Gets the vertex buffer for the model.
  * @param none
  * @return SPtr to the vertex buffer.
  */
  BOW_CORE_EXPORT
  SPtr<VertexBuffer>
  getVertexBuffer() const;

  /**
  * @brief
  *  Gets the index buffer for the model.
  * @param none
  * @return SPtr to the index buffer.
  */
  BOW_CORE_EXPORT
  SPtr<IndexBuffer>
  getIndexBuffer() const;

 private:
   Vector<ModelVertex> m_vertices;
   Vector<uint16> m_indices;
   SPtr<VertexBuffer> m_vertexBuffer;
   SPtr<IndexBuffer> m_indexBuffer;
};
}
