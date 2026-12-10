/************************************************************************/
/**
 * @file bowVector4.h
 * @author Samuel G
 * @date 24/09/2026
 * @brief Represents a Vector4.
 */
 /************************************************************************/
#pragma once

#include "bowUtilitiesRequisites.h"

namespace bowEngineSDK
{
class BOW_UTILITIES_EXPORT Vector4
{
public:
  /********************************************/
  /*  constructors  */
  /********************************************/

  /*
  * @Brief
  * Default constructor.
  */
  Vector4() = default;

  /*
  * @brief
  *  Constructor from given values.
  */
  Vector4(float X, float Y, float Z, float W);

  /*
  * @brief
  *  Constructor from a vector 2.
  //*/
  //Vector4(Vector4&,float Z, float W);

  //*
  //* @brief
  //*  Constructor from a vector 3.
  //*/
  //Vector4(Vector3&, float W);

  /*
  * @brief
  *  Constructor from an array.
  */
  explicit Vector4(const float values[4]);

  /*
  * @brief
  *  Default destructor.
  */
  ~Vector4() = default;

  /********************************************/
  /*  METHODS  */
  /********************************************/

  /*
  * brief
  *  Calculates the dot product between two vectors.
  * @param CONST VECTOR4
  * @return FLOAT
  *  The scalar result from the dot product.
  */
  float
  dot(const Vector4& vector) const;

  /*
  * @brief
  *  Calculates the cross product between two vectors.
  * @param CONST VECTOR4
  * @return VECTOR4
  *  A Vector4 containing the 3D cross product with w set to zero.
  */
  Vector4
  cross(const Vector4& vector) const;

  /*
  * @brief
  *  Calculates the magnitude of the vector.
  * @param NONE
  * @return
  *  The magnitude of the vector.
  */
  float
  magnitude() const;

  /*
  * @brief
  *  Calculates the square magnitude of the vector.
  * @param NONE
  * @return
  *  Returns the square magnitude of the vector.
  */
  float
  sqrMagnitude() const;

  /*
  * @brief
  *  Calculates the distance between two vectors.
  * @param CONST VECTOR4
  * @return
  *  The distance between two vectors
  */
  float
  distance(const Vector4& vector) const;

  /*
  * @brief
  *  Calculates the square distance between two vectors.
  * @param CONST VECTOR4
  * @return
  *  The distance between two vectors.
  */
  float
  sqrDistance(const Vector4& vector) const;

  Vector4
  normalize() const;

  /********************************************/
  /*  OPERATORS  */
  /********************************************/


  /*
  * @brief
  *  Makes an addition to the values of the vector with a given value.
  * @param cons Vector4
  * @return Vector4&
  */
  FORCEINLINE Vector4&
  operator+=(const Vector4& vector) noexcept;


  /*
  * @brief
  *  Subtracts the value in the vector for a given value.
  * @param Const Vector4
  * @return Vector4&
  */
  FORCEINLINE Vector4&
  operator-=(const Vector4& vector) noexcept;

  /*
  * @brief
  *  Multiplies the vector for a given value.
  * @param float
  * @return Vector4&
  */
  FORCEINLINE Vector4&
  operator*=(float scalar) noexcept;

  /*
  * @brief
  * @param float
  * @return Vector4&
  */
  FORCEINLINE Vector4&
  operator/=(float scalar) noexcept;

  /*
  * @brief
  *  Makes the addition between a value and the values in the vector.
  * @param Vector4
  * @return Vector4&
  *  Returns the
  */
  FORCEINLINE Vector4
  operator+(const Vector4& value) const noexcept;

  /*
  * @brief
  *  Makes the subtraction between a value and the values in the vector.
  * @param Vector4
  * @return Vector4&
  *  Returns a pointer to a subtracted vector.
  */
  FORCEINLINE Vector4
  operator-(const Vector4& value) const noexcept;

  /*
  * @brief
  *  Multiplies the values of this for the scalar.
  * @param float Scalar.
  * @return Vector4&
  *  Returns pointer to this as a multiplied vector.
  */
  FORCEINLINE Vector4
  operator*(float scalar) const noexcept;

  /*
  * @brief
  *  Divides the values in a vector.
  * @param float
  *  Scalar to divide the vector to.
  * @return Vector4
  */
  FORCEINLINE Vector4
  operator/(float scalar) const noexcept;

  /*
  * @brief
  *  Checks if all the values in the vectors are the same.
  * @param Vector4
  * @return bool
  *  Returns true if both values are the same.
  */
  FORCEINLINE bool
  operator==(const Vector4& value) const noexcept;

  /*
  * @brief
  *  Checks if any of the values inside a vector are different to this.
  * @param Vector4&
  * @return true
  *  Returns true if any of the values are different.
  */
  FORCEINLINE bool
  operator!=(const Vector4& vector) const noexcept;

  /********************************************/
  /*  MEMBERS  */
  /********************************************/
  float x;
  float y;
  float z;
  float w;
};


FORCEINLINE Vector4&
Vector4::operator+=(const Vector4& vector) noexcept {
  x += vector.x;
  y += vector.y;
  z += vector.z;
  w += vector.w;
  return *this;
}

FORCEINLINE Vector4&
Vector4::operator-=(const Vector4& vector) noexcept {
  x -= vector.x;
  y -= vector.y;
  z -= vector.z;
  w -= vector.w;
  return *this;
}

FORCEINLINE Vector4&
Vector4::operator*=(float scalar) noexcept {
  x *= scalar;
  y *= scalar;
  z *= scalar;
  w *= scalar;
  return *this;
}

FORCEINLINE Vector4&
Vector4::operator/=(float scalar) noexcept {
  x /= scalar;
  y /= scalar;
  z /= scalar;
  w /= scalar;
  return *this;
}

FORCEINLINE Vector4
Vector4::operator*(float scalar) const noexcept {
  return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

FORCEINLINE Vector4
Vector4::operator+(const Vector4& vector) const noexcept {
  return Vector4(x + vector.x, y + vector.y, z + vector.z, w + vector.w);
}

FORCEINLINE Vector4
Vector4::operator-(const Vector4& vector) const noexcept {
  return Vector4(x - vector.x, y - vector.y, z - vector.z, w - vector.w);
}

FORCEINLINE Vector4
Vector4:: operator/(float scalar) const noexcept {
  return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
}

FORCEINLINE bool
Vector4::operator==(const Vector4& vector) const noexcept {
  return x == vector.x && y == vector.y && z == vector.z && w == vector.w;
}


FORCEINLINE bool
Vector4::operator!=(const Vector4& vector) const noexcept {
  return x != vector.x || y != vector.y;
}
}///namespace bowEngineSDK
