#pragma once

#include "bowVector2.h"
#include "bowVector4.h"

namespace  bowEngineSDK
{

struct ModelVertex
{
  Vector4 position;
  Vector4 normals;
  Vector4 tangents;
  Vector4 binormals;
  Vector2 texture;
};

}/// name space bowEngineSDK
