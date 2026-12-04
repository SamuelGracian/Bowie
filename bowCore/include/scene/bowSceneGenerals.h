#pragma once
#include "bowMatrix.h"
#include "bowVector4.h"
#include "bowVector3.h"
#include "bowVector2.h"

namespace  bowEngineSDK
{
namespace COMPONENT_TAG
{
enum E
{
  Model = 0,
  Texture = 1,
  BoundingBox = 2,
};
} /// name space COMPONENT_TAG

struct ModelVertex
{
  Vector4 position;
  Vector4 normals;
  Vector4 tangents;
  Vector4 binormals;
  Vector2 texture;
};

}/// name space bowEngineSDK
