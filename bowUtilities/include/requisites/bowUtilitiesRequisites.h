#pragma once
#include <iostream>

#include "bowPlatformDefines.h"
#include "bowPlatformTypes.h"
#include "bowSTDheaders.h"

#define BOW_LOG_ERROR(...) std::cerr << __VA_ARGS__ << '\n'

#define BOW_LOG_INFO(...) std::cout << __VA_ARGS__ << '\n'