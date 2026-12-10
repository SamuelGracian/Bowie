/************************************************************************/
/**
 * @file bowVector3.h
 * @author Samuel G
 * @date 24/09/2026
 * @brief Represents a Vector3.
 */
 /************************************************************************/
#pragma once

#include"bowUtilitiesRequisites.h"
#include "bowVector2.h"

namespace bowEngineSDK
{
class BOW_UTILITIES_EXPORT Vector3
{
public:

  /*
  * @brief
  *  Default constructor.
  */
  Vector3() = default;

  /*
  * @brief
  *  Constructor from given values.
  * @param float
  *  Values to make the vector ?
  */
  Vector3(float X, float Y, float Z);

  /*
  * @brief
  *  Constructor from  array
  */
  explicit Vector3(const float values[3]);

  /*
  * @brief
  *  Constructor from Vector2.
  */
  Vector3(const Vector2& vector, float Z);

  /*
  * @brief
  *  Copy constructor.
  */
  Vector3(const Vector3& vector);

  /*
  * @brief
  *  Default destructor.
  */
  ~Vector3() = default;

  /*
  * @brief
  *  Calculates the dor product from 2 vectors.
  * @param vector: vector to calculate the dot product with.
  * @return float
  *  The dot product from 2 vectors.
  */
  float
  dot(const Vector3& vector) const;

  /*
  * @brief
  * Calculates the cross product from 2 given vectors.
  * @param vector: vector to calculate the cross product with.
  * @return float
  * Returns the cross product from 2 vectors.
  */
  Vector3
  cross(const Vector3& vector) const;

  /*
  * @brief
  *  Calculates the magnitude from this vector.
  * @param none.
  * @return float
  *  Return the magnitude from this vector.
  */
  float
  magnitude() const;

  /*
  * @brief
  *  Calculate the sqr magnitude of the vector.
  * @param none
  * @return Sqr magnitude of this vector.
  */
  float
  sqrMagnitude() const;

  /*
  * @brief
  *  Calculates the distance between this and another vector.
  * @param vector: vector to calculate the distance with.
  * @return float
  * Returns the distance in float values.
  */
  float
  distance(const Vector3& vector) const;

  /*
  * @brief
  *  Calculates the sqr distance of 2 vectors.
  * @param vector: to calculate the sqr distance to.
  * @return Float
  */
  float
  sqrDistance(const Vector3& vector) const;

  /*
  * @brief
  *  Normalize this vector.
  * @param none
  * @return vector3
  *  Returns this vector as a new one but normalized.
  */
  Vector3
  normalize() const;

  /********************************************/
  /*  OPERTATORS  */
  /********************************************/

  /*
  * @brief
  *  Makes an addition to the values of the vector with a given value.
  * @param cons Vector3
  * @return Vector3&
  */
  FORCEINLINE Vector3&
  operator+=(const Vector3& vector) noexcept;


  /*
  * @brief
  *  Subtracts the value in the vector for a given value.
  * @param Const Vector3
  * @return Vector3&
  */
  FORCEINLINE Vector3&
  operator-=(const Vector3& vector) noexcept;

  /*
  * @brief
  *  Multiplies the vector for a given value.
  * @param float
  * @return Vector3&
  */
  FORCEINLINE Vector3&
  operator*=(float scalar) noexcept;

  /*
  * @brief
  * @param float
  * @return Vector3&
  */
  FORCEINLINE Vector3&
  operator/=(float scalar) noexcept;

  /*
  * @brief
  *  Makes the addition between a value and the values in the vector.
  * @param Vector3
  * @return Vector3&
  *  Returns the
  */
  FORCEINLINE Vector3
  operator+(const Vector3& value) const noexcept;

  /*
  * @brief
  *  Makes the substraction between a value and the values in the vector.
  * @param Vector3
  * @return Vector3&
  *  Returns a pointer to a substracted vector.
  */
  FORCEINLINE Vector3
  operator-(const Vector3& value) const noexcept;

  FORCEINLINE Vector3
  operator- () const noexcept;

  /*
  * @brief
  *  Multiplies the values of this for the scalar.
  * @param float Scalar.
  * @return Vector3&
  *  Returns pointer to this as a multiplied vector.
  */
  FORCEINLINE Vector3
  operator*(float scalar) const noexcept;

  /*
  * @brief
  *  Divides the values in a vector vector
  * @param float
  *  Scalar to divide the vector to.
  * @return Vector3
  */
  FORCEINLINE Vector3
  operator/(float scalar) const noexcept;

  /*
  * @brief
  *  Checks if all the values in the vectors are the same.
  * @param Vector3
  * @return bool
  *  Returns true if both values are the same.
  */
  FORCEINLINE bool
  operator==(const Vector3& value) const noexcept;

  /*
  * @brief
  *  Checks if any of the values inside a vector are different to this.
  * @param Vector3&
  * @return true
  *  Returns true if any of the values are different.
  */
  FORCEINLINE bool
  operator!=(const Vector3& vector) const noexcept;

  /********************************************/
  /*  MEMBERS  */
  /********************************************/

  static const Vector3 ZERO;
  static const Vector3 UP;
  static const Vector3 ONE;

  float x;
  float y;
  float z;
};

FORCEINLINE Vector3&
Vector3::operator+=(const Vector3& vector) noexcept {
  x += vector.x;
  y += vector.y;
  z += vector.z;
  return *this;
}

FORCEINLINE Vector3&
Vector3::operator-=(const Vector3& vector) noexcept {
  x -= vector.x;
  y -= vector.y;
  z -= vector.z;
  return *this;
}

FORCEINLINE Vector3&
Vector3::operator*=(float scalar) noexcept {
  x *= scalar;
  y *= scalar;
  z *= scalar;
  return *this;
}

FORCEINLINE Vector3& //return ref, no const
Vector3::operator/=(float scalar) noexcept {
  if (scalar == 0.0f) {
    return *this;
  }
  const float invScalar = 1 / scalar;

  x *= invScalar;
  y *= invScalar;
  z *= invScalar;
  return *this;
}

FORCEINLINE Vector3
Vector3::operator* (float scalar) const noexcept {
  return Vector3(x * scalar, y * scalar, z * scalar);
}

FORCEINLINE Vector3
Vector3::operator+(const Vector3& vector) const noexcept {
  return Vector3(x + vector.x, y + vector.y, z + vector.z);
}

FORCEINLINE Vector3
Vector3::operator-(const Vector3& vector)const noexcept {
  return Vector3(x - vector.x, y - vector.y, z - vector.z);
}

FORCEINLINE Vector3
Vector3::operator-()const noexcept {
  return Vector3(-x, -y, -z);
}

FORCEINLINE Vector3
Vector3:: operator/(float scalar) const noexcept {
  const float invScalar = 1 / scalar;
  return Vector3(x * invScalar, y * invScalar, z * invScalar);
}

FORCEINLINE bool
Vector3::operator==(const Vector3& vector) const noexcept { //const func
  return x == vector.x && y == vector.y && z == vector.z;
}

FORCEINLINE bool
Vector3::operator!=(const Vector3& vector) const noexcept {
  return x != vector.x || y != vector.y || z != vector.z;
}

}///namespace bowEngineSDK
