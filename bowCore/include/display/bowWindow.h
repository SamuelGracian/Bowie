/************************************************************************/
/**
 * @file bowWindow.h
 * @author Samuel G
 * @date 13/10/2026
 * @brief
 *  Base class to represent a window.
 */
/*************************************************************************/

#pragma once

#if BOW_PLATFORM ==  BOW_PLATFORM_WIN32
#include <Windows.h>
#endif

#include "bowCoreRequisites.h"

namespace bowEngineSDK
{
using DisplaySurfaceHandler = void*;

class BOW_CORE_EXPORT DisplaySurface
{
 public:

  /*
  * @brief
  *  Default constructor.
  */
  DisplaySurface() = default;

  /**
  * @brief
  *  copy constructor deleted, to avoid copying the window handler.
  */
  DisplaySurface(const DisplaySurface&) = delete;

  /*
  * @brief
  *  Operator= deleted, to avoid copying the window handler.
  */
  DisplaySurface
  operator=(const DisplaySurface&) = delete;

  /*
  * @brief
  * Constructor from given values
  */
  DisplaySurface(int32 _width, int32 _height)
    : m_width(_width),
      m_height(_height),
      m_handler(nullptr)
  {}

  /*
  * @brief
  *  Default destructor.
  */
  ~DisplaySurface() ;

  /**
  * @brief
  *  Initializes the window with the given parameters.
  * @param width: window width.
  * @param height: window height.
  * @param windowName: window name.
  * @return bool
  */
  bool
  init(int32 _width, int32 _height, const String& windowName);

  /**
  * @brief
  *  Processes the messages of the window.
  * @param none
  * @return bool.
  */
  bool
  processMessages();

  /**
  * @brief
  *  Get the height of the window.
  * @param none
  * @return int32
  */
  FORCEINLINE int32
  getHeight() const { return m_height; }

  /**
  * @breif
  * Get the width of the window.
  * @param none
  * @return int32
  */
  FORCEINLINE int32
  getWidth() const { return m_width; }

  /**
  * @brief
  *  Get the client width of the window.
  * @param none
  * @return int32.
  */
  FORCEINLINE int32
  getClientWidth()  const { return m_clientWidth; }

  /**
  * @brief
  * Gets the client height of the window.
  * @param none
  * @return int32
  */
  FORCEINLINE int32
  getClientHeight() const { return m_clientHeight; }

  /**
  * @brief
  *  Get the window handler.
  * @param none
  * @return DisplaySurfaceHandler
  */
  FORCEINLINE DisplaySurfaceHandler
  getHandle() const { return m_handler; }

private:
  int32 m_width = 0;
  int32 m_height = 0;

  /*
  * Client sizes
  * *To do* Changed them to be calculated, instead of saved
  */
  int32 m_clientWidth = 0;
  int32 m_clientHeight = 0;
  
  /*
  * Window handler
  */
  DisplaySurfaceHandler m_handler = nullptr;
};
}/// name space bowEngineSDK
