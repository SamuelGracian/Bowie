/************************************************************************/
/**
 * @file bowDx11SamplerState.h
 * @author Samuel G
 * @date 20/10/2026
 * @brief
 * Dx11 implementation for sampler state.
 */
 /*************************************************************************/
#pragma once

#include "bowSamplerState.h"
#include "bowDx11Requisites.h"

namespace bowEngineSDK
{
class Dx11SamplerState : public SamplerState
{
 public:
   
   /**
   * @brief
   * Default constructor, sets the sampler state as nullptr.
   */
  Dx11SamplerState() : samplerState(nullptr) {}
  
  /**
  * @brief
  *  Default destructor, releases the sampler state.
  */
  ~Dx11SamplerState() {
  if (samplerState) {
    safeRelease(samplerState);
   }
  }
  
  ID3D11SamplerState* samplerState;
};
}/// namespace bowEngineSDK
