/************************************************************************/
/**
 * @file bowVector2Int.h
 * @author Samuel G
 * @date 26/09/2026
 * @brief Represents a Vector2 of only int values.
 */
 /************************************************************************/
#pragma once

#include"bowUtilitiesRequisites.h"

namespace bowEngineSDK
{
class BOW_UTILITIES_EXPORT Vector2Int
{
public:

  /********************************************/
  /*  CONSTRUCTORS, DESTRUCTORS  */
  /********************************************/
  /*
  * @brief
  *  Default constructor.
  * @parma NONE
  */
  Vector2Int() = default;

  /* @brief
  *  Constructor from given values
  * @param int32, int32
  */
  Vector2Int(int32 X, int32 Y);

  /*
  * @brief
  *  Constructor from an array.
  * @param int32 [2]
  */
  explicit Vector2Int(const int32 values[2]);

  /*
  * @brief
  *  Default destructor.
  */
  ~Vector2Int() = default;

  /********************************************/
  /*  METHODS  */
  /********************************************/

  /*
  * @brief
  *  Calculates the dot product with another vector.
  * @param const Vector2Int&
  * @return
  *  Returns the dot product calculates with another vector.
  */
  int32
  dot(const Vector2Int& vector) const;

  /*
  * @brief
  *  Calculates the cross product with another vector.
  * @param const Vector2Int&
  * @return
  *  Cross product from 2 vectors.
  */
  int32
  cross(const Vector2Int& vector) const;

  /*
  * @brief
  *  Calculates the magnitude (length of the vector).
  * @param NONE
  * @return int32
  *  The lenght of the vector.
  */
  int32
  magnitude() const;

  /*
  * @brief
  *  Calculates the square magnitude (length) of this vector.
  * @param NONE
  * @return
  *  The length of the vector.
  */
  int32
  sqrMagnitude() const;

  /*
  * @brief
  *  Calculates the distance between this and another vector.
  * @param const Vector2Int&
  * @return int
  *  Returns the distance between two vectors.
  */
  int32
  distance(const Vector2Int& vector) const;

  /*
  * @brief
  *  Calculates the distance between two vectors without using sqr.
  * @param vector: vector to calculate the distance with.
  * @return INT
  *  Returns the raw distance between two vectors.
  */
  int32
  sqrDistance(const Vector2Int& vector) const;

  /*
  * @brief
  *  Normalize this vector
  * @param none.
  * @return
  *  Returns a new normalize vector2 (This new vectors are float, its values)
  */
  //Vector2
  //  normalize() const;

  /********************************************/
  /*  MEMBERS  */

  /********************************************/

  int32 x;
  int32 y;

  /********************************************/
  /*  OPERATORS  */
  /********************************************/
  /*
  * @brief
  *  Makes an addition to the values of the vector with a given value.
  * @param vector: to make the addition with.
  * @return Vector2&
  */
  FORCEINLINE Vector2Int&
  operator+=(const Vector2Int& vector) noexcept;


  /*
  * @brief
  *  Subtracts the value in the vector for a given value.
  * @param vector to make the subtraction with.
  * @return new vector2
  */
  FORCEINLINE Vector2Int&
  operator-=(const Vector2Int& vector) noexcept;

  /*
  * @brief
  *  Multiplies the vector for a given value.
  * @param scalar: value to multiply the vector to.
  * @return Vector2&
  */
  FORCEINLINE Vector2Int&
  operator*=(int32 scalar) noexcept;

  /*
  * @brief
  * @param scalar: value to divide the vector to.
  * @return Vector2&
  */
  FORCEINLINE Vector2Int&
  operator/=(int32 scalar) noexcept;

  /*
  * @brief
  *  Makes the addition between a value and the values in the vector.
  * @param vector: to make the addition with.
  * @return Vector2Int&
  *  Returns the
  */
  FORCEINLINE Vector2Int
  operator+(const Vector2Int& vector) const noexcept;

  /*
  * @brief
  *  Makes the subtraction between a value and the values in the vector.
  * @param vector: vector to make the subtraction with.
  * @return Vector2Int&
  *  Returns a pointer to a subtracted vector.
  */
  FORCEINLINE Vector2Int
  operator-(const Vector2Int& vector) const noexcept;

  /*
  * @brief
  *  Multiplies the values of this for the scalar.
  * @param scalar: value used to multiply each vector component.
  * @return Vector2Int&
  *  Returns pointer to this as a multiplied vector.
  */
  FORCEINLINE Vector2Int
  operator*(int32 scalar) const noexcept;

  /*
  * @brief
  *  Divides the values in a vector.
  * @param scalar: value used to divide each vector component.
  *  Scalar to divide the vector to.
  * @return Vector2Int
  */
  FORCEINLINE Vector2Int
  operator/(int32 scalar) const noexcept;

  /*
  * @brief
  *  Checks if all the values in the vectors are the same.
  * @param vector: vector that will be compared to this.
  * @return bool
  *  Returns true if both values are the same.
  */
  FORCEINLINE bool
  operator==(const Vector2Int& vector) const noexcept;

  /*
  * @brief
  *  Checks if any of the values inside a vector are different to this.
  * @param vector: that will be used to check if its different from each other.
  * @return true
  *  Returns true if any of the values are different.
  */
  FORCEINLINE bool
  operator!=(const Vector2Int& vector) const noexcept;

};

// Method definitions remain inside the namespace
FORCEINLINE Vector2Int&
Vector2Int::operator+=(const Vector2Int& vector) noexcept {
  x += vector.x;
  y += vector.y;
  return *this;
}

FORCEINLINE Vector2Int&
Vector2Int::operator-=(const Vector2Int& vector) noexcept {
  x -= vector.x;
  y -= vector.y;
  return *this;
}

FORCEINLINE Vector2Int&
Vector2Int::operator*=(int32 scalar) noexcept {
  x *= scalar;
  y *= scalar;
  return *this;
}

FORCEINLINE Vector2Int&
Vector2Int::operator/=(int32 scalar) noexcept {
  x /= scalar;
  y /= scalar;
  return *this;
}

FORCEINLINE Vector2Int
Vector2Int::operator* (int32 scalar) const noexcept {
  return Vector2Int(x * scalar, y * scalar);
}

FORCEINLINE Vector2Int
Vector2Int::operator+(const Vector2Int& vector) const noexcept {
  return Vector2Int(x + vector.x, y + vector.y);
}

FORCEINLINE Vector2Int
Vector2Int::operator-(const Vector2Int& vector) const noexcept {
  return Vector2Int(x - vector.x, y - vector.y);
}

FORCEINLINE Vector2Int
Vector2Int:: operator/(int32 scalar) const noexcept {
  return Vector2Int(x / scalar, y / scalar);
}

FORCEINLINE bool
Vector2Int::operator==(const Vector2Int& vector) const noexcept {
  return x == vector.x && y == vector.y;
}


FORCEINLINE bool
Vector2Int::operator!=(const Vector2Int& vector) const noexcept {
  return x != vector.x || y != vector.y;
}

}///namespace bowEngineSDK
