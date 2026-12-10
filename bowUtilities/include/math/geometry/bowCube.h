/************************************************************************/
/**
 * @file bowCube.h
 * @author Samuel G
 * @date 01/10/2026
 * @brief Represents a cube allign in both axis.
 */
 /************************************************************************/
#pragma once

#include "bowUtilitiesRequisites.h"
#include "bowVector3.h"

namespace bowEngineSDK
{
class Vector3;
class BOW_UTILITIES_EXPORT AAB
{
public:

  /********************************************/
  /*  CONSTRUCTORS, DESTRUCTORS  */
  /********************************************/

  /*
  * @brief
  *  Axis Align Box Default constructor.
  * @param none
  */
  AAB() = default;

  /*
  * @brief
  *  Constructor with given vectors.
  * @param CONST VECTOR3&, CONST VECTOR3&
  *  min = minumm point in the cube, max = max point in the cube.
  */
  AAB(const Vector3& min, const Vector3& max);

  /**
  * @brief
  *  Something something
  */
  AAB(const Vector<Vector3>& dots);

  /*
  * @brief
  *  Default constructor.
  * @param none.
  */
  ~AAB() = default;

  /********************************************/
  /*  METHODS  */
  /********************************************/

  /*
  * @brief
  *  Gets the center point of the cube.
  * @param none
  * @return VECTOR3
  *  Returns a vector representing the center of the cube.
  */
  Vector3
  getCenter() const;

  /*
  * @brief
  *  Get the size of the cube
  * @param none
  * @return VECTOR3
  *  Returns a vector where every value represents the size in each axis.
  */
  Vector3
  getSize() const;

  /*
  * @brief
  *  Moves the box to another location.
  * @param VECTOR3&
  *  Position to move the box to 
  * @return none
  */
  void
  moveTo(const Vector3& position);

  void
  growByPoint(const Vector3& point);

  /********************************************/
  /*  MEMBERS  */
  /********************************************/

  Vector3 minPoint;
  Vector3 maxPoint;

};
}///namespace bowEngineSDK
