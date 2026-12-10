/************************************************************************/
/**
 * @file bowDx11DepthStencilView.h
 * @author Samuel G
 * @date 16/10/2026
 * @brief
 *  Class containing Dx11 depth stencil view objects.
 */
 /*************************************************************************/
#pragma once

#include "bowDepthStencilView.h"
#include "bowDx11Requisites.h"

namespace bowEngineSDK
{
class Dx11DepthStencilView : public DepthStencilView
{
 public:
   /*
   * @brief
   *  Default constructor. Sets all the objects as nullptr.
   */
  Dx11DepthStencilView()
   : m_depthStencilView(nullptr),
     m_shadowSRV(nullptr),
     m_depthTexture(nullptr)
  {}
 
  /**
  * @brief default destructor.
  */
  ~Dx11DepthStencilView();

  /**
  * @brief
  *  Gets the clear flags
  * @param flags:
  * @return returns a uint32 containing the equivalent Dx11 clear flag.
  */
  static uint32
  getClearFlagsDx11(const CLEAR_FLAGS::E _flags);

  /*
  * @brief
  *  Checks if a specific bit is enabled inside the bitmask.
  * @param flag: the complete set of flags currently enabled.
  *   felgToCheck: the individual flag to test.
  * @return returns true if the stencil has a flag set.
  */
  static bool
  hasFlag(CLEAR_FLAGS::E _flag,
          CLEAR_FLAGS::E _flagToCheck);

  ID3D11DepthStencilView* m_depthStencilView;
  ID3D11ShaderResourceView* m_shadowSRV;
  ID3D11Texture2D* m_depthTexture;
};
}
