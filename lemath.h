#ifndef CMATH_H
#define CMATH_H

#include <math.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include"types.h"

#define	MM_PI 3.14159265358979323846
#define DEGTORAD( a ) ( ( (a) * MM_PI ) / 180.0F )
#define RADTODEG( a ) ( ( (a) * 180.0f ) / MM_PI )

struct Vec2
{
	float x, y;
};

struct Vec3
{
	float x, y, z;

	inline Vec3& operator+=(const Vec3& a);
	inline Vec3& operator-=(const Vec3& a);
	inline Vec3& operator*=(float a);
	inline Vec3& operator/=(float a);

	inline float& operator[](unsigned int Row);
	inline const float& operator[](unsigned int Row) const;

	float Length(void) const;
	Vec3& Normalize(void);

	Vec3();
	Vec3(float _x, float _y, float _z);
};

struct Vec4
{
	float x, y, z, w;

	Vec4();
	Vec4(float _x, float _y, float _z, float _w);
};

struct Matrix3x3 {
	union {
		struct {
			float        _11, _12, _13;
			float        _21, _22, _23;
			float        _31, _32, _33;

		};
		float m[3][3];
	};

	Matrix3x3();
	Matrix3x3(const Vec3& vector);

	inline float GetElement(int Row, int Column) const;
	inline Matrix3x3& SetElement(int Row, int Column, float Value);

	inline float& operator()(unsigned int Row, unsigned int Column);
	inline const float& operator()(unsigned int Row, unsigned int Column) const;
};

struct Matrix4x4 {
	union {
		struct {
			float        _11, _12, _13, _14;
			float        _21, _22, _23, _24;
			float        _31, _32, _33, _34;
			float        _41, _42, _43, _44;

		};
		float m[4][4];
	};

	Matrix4x4 Inverse( void );
};


/* Vector 2D */

#define VEC2SET(V, X, Y) \
	V.x = X;\
	V.y = Y

#define VEC2ZERO(v) \
	v.x = 0.f; \
	v.y = 0.f

inline float Vec2LengthSQR( const Vec2& v )
{
	return v.x * v.x + v.y * v.y;
}

inline float Vec2Length( const Vec2& v )
{
	return (float)sqrt(v.x * v.x + v.y * v.y);
}


inline Vec2 Vec2Add( const Vec2& a, const Vec2& b )
{
	Vec2 v;
	v.x = a.x + b.x;
	v.y = a.y + b.y;
	return v;
}

inline Vec2 Vec2Subtract( const Vec2& a, const Vec2& b )
{
	Vec2 v;
	v.x = a.x - b.x;
	v.y = a.y - b.y;
	return v;
}

inline Vec2 Vec2Mul( const Vec2& a, const Vec2& b )
{
	Vec2 v;
	v.x = a.x * b.x;
	v.y = a.y * b.y;
	return v;
}

inline Vec2 Vec2Div( const Vec2& a, const Vec2& b )
{
	Vec2 v;
	v.x = a.x / b.x;
	v.y = a.y / b.y;
	return v;
}

inline Vec2 Vec2Addf( const Vec2& a, const float b )
{
	Vec2 v;
	v.x = a.x + b;
	v.y = a.y + b;
	return v;
}

inline Vec2 Vec2Subtractf( const Vec2& a, const float b )
{
	Vec2 v;
	v.x = a.x - b;
	v.y = a.y - b;
	return v;
}

inline Vec2 Vec2Mulf( const Vec2& a, const float b )
{
	Vec2 v;
	v.x = a.x * b;
	v.y = a.y * b;
	return v;
}

inline Vec2 Vec2Divf( const Vec2& a, const float b )
{
	Vec2 v;
	v.x = a.x / b;
	v.y = a.y / b;
	return v;
}

inline float Vec2Distance( const Vec2& a, const Vec2& b )
{
	Vec2 v;
	v = Vec2Subtract (b, a);
	return Vec2Length( v );
}

inline Vec2 Vec2Normalize( const Vec2& v )
{
	float len;
	Vec2 n;
	len = Vec2Length( v );
	n.x = v.x / len;
	n.y = v.y / len;
	return n;
}

inline Vec2 Vec2Rotate(const Vec2& p, float angle)
{
	Vec2 v;
	v.x = p.x * (float)cos(angle) - p.y * (float)sin(angle);
	v.y = p.x * (float)sin(angle) + p.y * (float)cos(angle);
	return v;
}

inline Vec2 Vec2AngleToDirection( float angle )
{
	Vec2 v;
	v.x = (float)cosf( angle );
	v.y = (float)sinf( angle );
	return v;
}

/* Vector 3D */

#define VEC3SET(V, X, Y, Z) \
	V.x = X;\
	V.y = Y;\
	V.z = Z

#define VEC3ZERO(v) \
	v.x = 0.f; \
	v.y = 0.f; \
	v.z = 0.f 

inline float Vec3LengthSQR(const Vec3& v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline float Vec3Length(const Vec3& v)
{
	return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline Vec3 Vec3Add(const Vec3& a, const Vec3& b)
{
	Vec3 v;
	v.x = a.x + b.x;
	v.y = a.y + b.y;
	v.z = a.z + b.z;
	return v;
}

inline Vec3 Vec3Subtract(const Vec3& a, const Vec3& b)
{
	Vec3 v;
	v.x = a.x - b.x;
	v.y = a.y - b.y;
	v.z = a.z - b.z;
	return v;
}

inline Vec3 Vec3Mul(const Vec3& a, const Vec3& b)
{
	Vec3 v;
	v.x = a.x * b.x;
	v.y = a.y * b.y;
	v.z = a.z * b.z;
	return v;
}

inline Vec3 Vec3Div(const Vec3& a, const Vec3& b)
{
	Vec3 v;
	v.x = a.x / b.x;
	v.y = a.y / b.y;
	v.z = a.z / b.z;
	return v;
}

inline Vec3 Vec3Addf(const Vec3& a, const float b)
{
	Vec3 v;
	v.x = a.x + b;
	v.y = a.y + b;
	v.z = a.z + b;
	return v;
}

inline Vec3 Vec3Subtractf(const Vec3& a, const float b)
{
	Vec3 v;
	v.x = a.x - b;
	v.y = a.y - b;
	v.z = a.z - b;
	return v;
}

inline Vec3 Vec3Mulf(const Vec3& a, const float b)
{
	Vec3 v;
	v.x = a.x * b;
	v.y = a.y * b;
	v.z = a.z * b;
	return v;
}

inline Vec3 Vec3Divf(const Vec3& a, const float b)
{
	Vec3 v;
	v.x = a.x / b;
	v.y = a.y / b;
	v.z = a.z / b;
	return v;
}

inline float Vec3Distance(const Vec3& a, const Vec3& b)
{
	Vec3 v;
	v = Vec3Subtract(b, a);
	return Vec3Length(v);
}

inline Vec3 Vec3Normalize(const Vec3& v)
{
	float len;
	Vec3 n;
	len = Vec3Length(v);
	n.x = v.x / len;
	n.y = v.y / len;
	n.z = v.z / len;
	return n;
}

inline Vec3 Vec3Rotate(const Vec3& p, float angle)
{
	Vec3 v;
	v.x = p.x * (float)cos(angle) - p.y * (float)sin(angle);
	v.y = p.x * (float)sin(angle) + p.y * (float)cos(angle);
	return v;
}

inline Vec3 CrossProduct(const Vec3& a, const Vec3& b)
{
	float x = a.y * b.z - a.z * b.y;
	float y = a.z * b.x - a.x * b.z;
	float z = a.x * b.y - a.y * b.x;
	return Vec3( x, y, z );
}

inline float DotProduct(const Vec3& a, const Vec3& b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

// C++ operators

inline Vec3 operator+(const Vec3& a, const Vec3& b)
{
	return Vec3Add(a, b);
}

inline Vec3 operator+(const Vec3& a, float b)
{
	return Vec3Addf(a, b);
}

inline Vec3 operator+(float b, const Vec3& a)
{
	return Vec3Addf(a, b);
}

inline Vec3 operator-(const Vec3& a, const Vec3& b)
{
	return Vec3Subtract(a, b);
}

inline Vec3 operator-(const Vec3& a, float b)
{
	return Vec3Subtractf(a, b);
}

inline Vec3 operator-(float b, const Vec3& a)
{
	return Vec3Subtractf(a, b);
}

inline Vec3 operator*(const Vec3& a, const Vec3& b)
{
	return Vec3Mul(a, b);
}

inline Vec3 operator*(const Vec3& a, float b)
{
	return Vec3Mulf(a, b);
}

inline Vec3 operator*(float b, const Vec3& a)
{
	return Vec3Mulf(a, b);
}

inline Vec3 operator/(const Vec3& a, const Vec3& b)
{
	return Vec3Div(a, b);
}

inline Vec3 operator/(const Vec3& a, float b)
{
	return Vec3Divf(a, b);
}

inline Vec3 operator/(float b, const Vec3& a)
{
	return Vec3Divf(a, b);
}

inline Vec3::Vec3()
{
	x = y = z = 0.0f;
}

inline Vec3::Vec3(float _x, float _y, float _z)
{
	x = _x;
	y = _y;
	z = _z;
}

inline Vec3& Vec3::operator+=(const Vec3& a)
{
	x += a.x;
	y += a.y;
	z += a.z;
	return *this;
}

inline Vec3& Vec3::operator-=(const Vec3& a)
{
	x -= a.x;
	y -= a.y;
	z -= a.z;
	return *this;
}

inline Vec3& Vec3::operator*=(float a)
{
	x *= a;
	y *= a;
	z *= a;
	return *this;
}

inline Vec3& Vec3::operator/=(float a)
{
	x /= a;
	y /= a;
	z /= a;
	return *this;
}

inline float& Vec3::operator[](unsigned int Row)
{
	ASSERT(Row < 3);

	switch (Row)
	{
	case 0:
		return x;
	case 1:
		return y;
	case 2:
		return z;
	default:
		break;
	}

	static float dumb = 0.0f;
	return dumb;
}

inline const float& Vec3::operator[](unsigned int Row) const
{
	ASSERT(Row < 3);

	switch (Row)
	{
	case 0:
		return x;
	case 1:
		return y;
	case 2:
		return z;
	default:
		break;
	}

	static float dumb = 0.0f;
	return dumb;
}

inline float Vec3::Length(void) const
{
	return (float)sqrt(x * x + y * y + z * z);
}

inline Vec3& Vec3::Normalize(void)
{
	float length = Length();
	if (length != 0)
	{
		x = x / length;
		y = y / length;
		z = z / length;
	}

	return *this;
}

inline Vec3 operator*(const Matrix3x3& matrix, const Vec3& vector)
{
	Vec3 result;

	for (int i = 0; i < 3; i++)
	{
		float value = 0;

		for (int k = 0; k < 3; k++)
		{
			value += matrix.GetElement(i, k) * vector[k];
		}

		result[i]= value;
	}

	return result;
}


inline Vec3 operator*(const Matrix4x4& matrix, const Vec3& vector)
{
	Vec3 result;

	for (int i = 0; i < 4; i++)
	{
		float value = 0;

		for (int k = 0; k < 4; k++)
		{
			value += matrix.m[i][k] * vector[k];
		}

		result[i] = value;
	}

	return result;
}

/* Vector 4D */

inline Vec4::Vec4()
{
	x = y= z= w= 0.0f;
}

inline Vec4::Vec4(float _x, float _y, float _z, float _w)
{
	x = _x;
	y = _y;
	z = _z;
	w = _w;
}

// Matrix

inline Matrix3x3::Matrix3x3()
{
	memset(m, 0, sizeof(m));
}

inline Matrix3x3::Matrix3x3(const Vec3& vector)
{
	m[0][0] = 0.0f;			m[0][1] = -vector.z;	m[0][2] = vector.y;
	m[1][0] = vector.z;		m[1][1] = 0.0f;			m[1][2] = -vector.x;
	m[2][0] = -vector.y;	m[2][1] = vector.x;		m[2][2] = 0.0f;
}

inline float Matrix3x3::GetElement(int Row, int Column) const
{
	return m[Row][Column];
}

inline Matrix3x3& Matrix3x3::SetElement(int Row, int Column, float Value)
{
	m[Row][Column] = Value;
	return *this;
}

inline float& Matrix3x3::operator()(unsigned int Row, unsigned int Column)
{
	ASSERT((Row < 3) && (Column < 3));
	return m[Row][Column];
}

inline const float& Matrix3x3::operator()(unsigned int Row, unsigned int Column) const
{
	ASSERT((Row < 3) && (Column < 3));
	return m[Row][Column];
}

inline Matrix3x3 operator*(float value, const Matrix3x3& matrix)
{
	Matrix3x3 result;

	for (int i = 0; i < 3; i++)
	{
		result(0, i) = value * matrix(0, i);
		result(1, i) = value * matrix(1, i);
		result(2, i) = value * matrix(2, i);
	}

	return result;
}

inline Matrix3x3 operator*(const Matrix3x3& a, const Matrix3x3& b)
{
	Matrix3x3 result;

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			float value = 0;

			for (int k = 0; k < 3; k++)
			{
				value += a.GetElement(i, k) * b.GetElement(k, j);
			}

			result.SetElement(i, j, value);
		}
	}

	return result;
}

inline Matrix3x3 operator+(const Matrix3x3& a, const Matrix3x3& b)
{
	Matrix3x3 result;

	for (int i = 0; i < 3; i++)
	{
		result(0, i) = a(0, i) + b(0, i);
		result(1, i) = a(1, i) + b(1, i);
		result(2, i) = a(2, i) + b(2, i);
	}

	return result;
}

// Functions

inline void OrthonormalizeOrientation(Matrix3x3& orientation)
{
	Vec3 X(orientation(0, 0), orientation(1, 0), orientation(2, 0));
	Vec3 Y(orientation(0, 1), orientation(1, 1), orientation(2, 1));
	Vec3 Z;

	X.Normalize();
	Z = CrossProduct(X, Y).Normalize();
	Y = CrossProduct(Z, X).Normalize();

	orientation(0, 0) = X[0]; orientation(0, 1) = Y[0]; orientation(0, 2) = Z[0];
	orientation(1, 0) = X[1]; orientation(1, 1) = Y[1]; orientation(1, 2) = Z[1];
	orientation(2, 0) = X[2]; orientation(2, 1) = Y[2]; orientation(2, 2) = Z[2];
}

inline Matrix3x3 Transpose(const Matrix3x3& a)
{
	Matrix3x3 result;
	for (int i = 0; i < 3; i++)
	{
		result(0, i) = a(i, 0);
		result(1, i) = a(i, 1);
		result(2, i) = a(i, 2);
	}

	return result;
}

/* Matrix4x4 */

inline Matrix4x4 operator*(const Matrix4x4& a, const Matrix4x4& b)
{
	Matrix4x4 result;

	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			float Value = 0;

			for (int k = 0; k < 4; k++)
			{
				Value += a.m[i][k] * b.m[k][j];
			}

			result.m[i][j] = Value;
		}
	}

	return result;
}

inline Matrix4x4 Matrix4x4::Inverse( void )
{
	float detInv = ( _11 * ( _22 * _33 - _23 * _32 ) -
		_12 * ( _21 * _33 - _23 * _31 ) +
		_13 * ( _21 * _32 - _22 * _31 ) );

	detInv= 1.0f / detInv;

	_11 =  detInv * ( _22 * _33 - _23 * _32 );
	_12 = -detInv * ( _12 * _33 - _13 * _32 );
	_13 =  detInv * ( _12 * _23 - _13 * _22 );
	_14 = 0.0f;

	_21 = -detInv * ( _21 * _33 - _23 * _31 );
	_22 =  detInv * ( _11 * _33 - _13 * _31 );
	_23 = -detInv * ( _11 * _23 - _13 * _21 );
	_24 = 0.0f;

	_31 =  detInv * ( _21 * _32 - _22 * _31 );
	_32 = -detInv * ( _11 * _32 - _12 * _31 );
	_33 =  detInv * ( _11 * _22 - _12 * _21 );
	_34 = 0.0f;

	_41 = -( _41 * _11 + _42 * _21 + _43 * _31 );
	_42 = -( _41 * _12 + _42 * _22 + _43 * _32 );
	_43 = -( _41 * _13 + _42 * _23 + _43 * _33 );
	_44 = 1.0f;

	return *this;
}

inline Matrix4x4 TransformMatrix(const Vec3& v)
{
	Matrix4x4 result;

	result.m[0][0] = 1.0f;
    result.m[1][0] = 0.0f;
    result.m[2][0] = 0.0f;
    result.m[3][0] = v.x;

    result.m[0][1] = 0.0f;
    result.m[1][1] = 1.0f;
    result.m[2][1] = 0.0f;
    result.m[3][1] = v.y;

    result.m[0][2] = 0.0f;
    result.m[1][2] = 0.0f;
    result.m[2][2] = 1.0f;
    result.m[3][2] = v.z;

    result.m[0][3] = 0.0f;
    result.m[1][3] = 0.0f;
    result.m[2][3] = 0.0f;
    result.m[3][3] = 1.0f;

	return result;
}

inline Matrix4x4 QuatRotateMatrix(const Vec4& quat)
{
	Matrix4x4 result;

	float wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;

	// calculate coefficients
	x2 = quat.x + quat.x; y2 = quat.y + quat.y;
	z2 = quat.z + quat.z;
	xx = quat.x * x2; xy = quat.x * y2; xz = quat.x * z2;
	yy = quat.y * y2; yz = quat.y * z2; zz = quat.z * z2;
	wx = quat.w * x2; wy = quat.w * y2; wz = quat.w * z2;

	result.m[0][0] = 1.0 - (yy + zz);	result.m[1][0] = xy - wz;
	result.m[2][0] = xz + wy;			result.m[3][0] = 0.0;

	result.m[0][1] = xy + wz;			result.m[1][1] = 1.0 - (xx + zz);
	result.m[2][1] = yz - wx;			result.m[3][1] = 0.0;

	result.m[0][2] = xz - wy;			result.m[1][2] = yz + wx;
	result.m[2][2] = 1.0 - (xx + yy);	result.m[3][2] = 0.0;

	result.m[0][3] = 0;					result.m[1][3] = 0;
	result.m[2][3] = 0;					result.m[3][3] = 1;

	return result;
}

#endif
