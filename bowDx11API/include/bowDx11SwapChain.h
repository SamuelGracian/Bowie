#pragma once 

#include "bowSwapChain.h"
#include "bowDx11Requisites.h"

namespace bowEngineSDK
{
class Dx11SwapChain : public SwapChain
{
 public:

  /*
  * @brief
  *  Default constructor, sets swap chain and back buffer as nullptr.
  */
  Dx11SwapChain()
    : m_swapChain(nullptr) , m_backBufferRT(nullptr)
  {}
  
  /*
  * @brief
  *  Default destructor
  */
  ~Dx11SwapChain();
  
  /**
  * @brief
  *  Presents the swap chain to the screen.
  * @param syncInterval: sync interval for the present.
  * @param flags: present flags.
  * @return none
  */
  void
  present(uint32 syncInterval, uint32 flags) override;
  
  /**
  * @brief
  *  gets the render target view of the back buffer.
  * @param none
  * @return SharedPtr<RenderTargetView>
  */
  SPtr<RenderTargetView>
  getRenderTargetView() override;
  
  
  IDXGISwapChain* m_swapChain;
  ID3D11RenderTargetView* m_backBufferRT;
};
}/// name space bowEngineSDK
