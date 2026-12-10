/************************************************************************/
/**
 * @file bowDx11Topology.h
 * @author Samuel G
 * @date 20/10/2026
 * @brief
 * Dx11 implementation for topology.
 */
 /*************************************************************************/
#pragma once 

#include "bowDx11Requisites.h"
#include "bowTopology.h"

namespace bowEngineSDK
{
class Dx11Topology : public Topology
{
  friend class Dx11GraphicsAPI;

 public:

  /**
  * @brief
  *  Default constructor, sets the topology as Dx11 undefined.
  */
  Dx11Topology();

  /*
  * @brief
  *  Default destructor.
  */
  ~Dx11Topology() = default;

  /**
  * @brief
  *  Gets the Dx11 topology.
  * @param none
  * @return D3D11_PRIMITIVE_TOPOLOGY
  */
  FORCEINLINE D3D11_PRIMITIVE_TOPOLOGY
  getDx11Topology() { return dx11Topology; }

 protected:

  /**
  * @brief
  *  Dx11 topology object.
  */
  D3D11_PRIMITIVE_TOPOLOGY dx11Topology;

};
}/// name space bowEngineSDK
