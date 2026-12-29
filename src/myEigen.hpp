#pragma once
#include <iostream>
#include <cmath>
#include <cstdint>
#include <cstring>


namespace myEigen {
	template<typename T>
	class Vector2 {
	public:
		T x, y;
		Vector2() :x(0), y(0) {}
		Vector2(T x) :x(x), y(x) {}
		Vector2(T x, T y) :x(x), y(y) {}
		Vector2<T>& operator=(const Vector2<T>& v) {
			x = v.x, y = v.y;
			return *this;
		}
		Vector2<T> operator+(const Vector2<T>& v) const {
			return Vector2(x + v.x, y + v.y);
		}
		Vector2<T>& operator+=(const Vector2<T>& v) {
			x += v.x, y += v.y;
			return *this;
		}
		Vector2<T> operator-(const Vector2<T>& v) const {
			return Vector2(x - v.x, y - v.y);
		}
		Vector2<T>& operator-=(const Vector2<T>& v) {
			x -= v.x, y -= v.y;
			return *this;
		}
		Vector2<T> operator-() const {
			return Vector2<T>(-x, -y);
		}
		template<typename U>
		Vector2<T> operator*(U s) const {
			return Vector2<T>(x * s, y * s);
		}
		Vector2<T> operator*(const Vector2<T>& v) const {
			return Vector2<T>(x * v.x, y * v.y);
		}
		template<typename U>
		Vector2<T>& operator*=(U s) {
			x *= s, y *= s;
			return *this;
		}
		template<typename U>
		Vector2<T> operator/(U s) const {
			return Vector2<T>(x / s, y / s);
		}
		Vector2<T> operator/(Vector2<T> v) const {
			return Vector2<T>(x / v.x, y / v.y);
		}
		template<typename U>
		Vector2<T>& operator/=(U s) {
			x /= s, y /= s;
			return *this;
		}
		float Norm() const {
			return x * x + y * y;
		}
		float Length() const {
			return std::sqrt(Norm());
		}
		Vector2<T>& Normalize() {
			float len = Length();
			if (len > 1e-8f) {
				operator/=(len);
			}
			else {
				x = 0;
				y = 0;
			}
			return *this;
		}
		friend std::ostream& operator<<(std::ostream& os, const Vector2<T>& v) {
			return os << v.x << "," << v.y;
		}
		friend Vector2<T> operator*(const T& r, const Vector2<T>& v) {
			return v * r;
		}
	};

	template<typename T>
	inline T dotProduct(const Vector2<T>& a, const Vector2<T>& b) {
		return (a.x * b.x + a.y * b.y);
	}

	template<typename T>
	inline Vector2<T> lerp(const Vector2<T>& a, const Vector2<T>& b, const float& t) {
		return a * (1 - t) + b * t;
	}

	typedef Vector2<float> Vector2f;
	typedef Vector2<int> Vector2i;

	template<typename T>
	class Vector3 {
	public:
		T x, y, z;
		Vector3() :x(0), y(0), z(0) {}
		Vector3(T x) :x(x), y(x), z(x) {}
		Vector3(T x, T y, T z) :x(x), y(y), z(z) {}
		Vector3<T>& operator=(const Vector3<T>& v) {
			x = v.x, y = v.y, z = v.z;
			return *this;
		}
		Vector3<T> operator+(const Vector3<T>& v) const {
			return Vector3(x + v.x, y + v.y, z + v.z);
		}
		Vector3<T>& operator+=(const Vector3<T>& v) {
			x += v.x, y += v.y, z += v.z;
			return *this;
		}
		Vector3<T> operator-(const Vector3<T>& v) const {
			return Vector3(x - v.x, y - v.y, z - v.z);
		}
		Vector3<T>& operator-=(const Vector3<T>& v) {
			x -= v.x, y -= v.y, z -= v.z;
			return *this;
		}
		Vector3<T> operator-() const {
			return Vector3<T>(-x, -y, -z);
		}
		template<typename U>
		Vector3<T> operator*(U s) const {
			return Vector3<T>(x * s, y * s, z * s);
		}
		Vector3<T> operator*(const Vector3<T>& v) const {
			return Vector3<T>(x * v.x, y * v.y, z * v.z);
		}
		template<typename U>
		Vector3<T>& operator*=(U s) {
			x *= s, y *= s, z *= s;
			return *this;
		}
		template<typename U>
		Vector3<T> operator/(U s) const {
			return Vector3<T>(x / s, y / s, z / s);
		}
		Vector3<T> operator/(Vector3<T> v) const {
			return Vector3<T>(x / v.x, y / v.y, z / v.z);
		}
		template<typename U>
		Vector3<T>& operator/=(U s) {
			x /= s, y /= s, z /= s;
			return *this;
		}
		float Norm() const {
			return x * x + y * y + z * z;
		}
		float Length() const {
			return std::sqrt(Norm());
		}
		Vector3<T>& Normalize() {
			float len = Length();
			if (len > 1e-8f) {
				operator/=(len);
			}
			else {
				x = 0;
				y = 0;
				z = 0;
			}
			return *this;
		}
		friend std::ostream& operator<<(std::ostream& os, const Vector3<T>& v) {
			return os << v.x << "," << v.y << "," << v.z;
		}
		friend Vector3<T> operator*(const T& r, const Vector3<T>& v) {
			return v * r;
		}
	};

	template<typename T>
	inline T dotProduct(const Vector3<T>& a, const Vector3<T>& b) {
		return (a.x * b.x + a.y * b.y + a.z * b.z);
	}

	template<typename T>
	inline Vector3<T> crossProduct(const Vector3<T>& a, const Vector3<T>& b) {
		return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
	}

	template<typename T>
	inline Vector3<T> lerp(const Vector3<T>& a, const Vector3<T>& b, const float& t) {
		return a * (1 - t) + b * t;
	}

	typedef Vector3<float> Vector3f;
	typedef Vector3<int> Vector3i;

	template<typename T>
	class Vector4 {
	public:
		T x, y, z, w;
		Vector4() :x(0), y(0), z(0), w(0) {}
		Vector4(T x) :x(x), y(x), z(x), w(x) {}
		Vector4(T x, T y, T z, T w) :x(x), y(y), z(z), w(w) {}
		Vector4<T>& operator=(const Vector4<T>& v) {
			x = v.x, y = v.y, z = v.z, w = v.w;
			return *this;
		}
		Vector4<T> operator+(const Vector4<T>& v) const {
			return Vector4(x + v.x, y + v.y, z + v.z, w + v.w);
		}
		Vector4<T>& operator+=(const Vector4<T>& v) {
			x += v.x, y += v.y, z += v.z, w += v.w;
			return *this;
		}
		Vector4<T> operator-(const Vector4<T>& v) const {
			return Vector4(x - v.x, y - v.y, z - v.z, w - v.w);
		}
		Vector4<T>& operator-=(const Vector4<T>& v) {
			x -= v.x, y -= v.y, z -= v.z, w -= v.w;
			return *this;
		}
		Vector4<T> operator-() const {
			return Vector4<T>(-x, -y, -z, -w);
		}
		template<typename U>
		Vector4<T> operator*(U s) const {
			return Vector4<T>(x * s, y * s, z * s, w * s);
		}
		Vector4<T> operator*(const Vector4<T>& v) const {
			return Vector4<T>(x * v.x, y * v.y, z * v.z, w * v.w);
		}
		template<typename U>
		Vector4<T>& operator*=(U s) {
			x *= s, y *= s, z *= s, w *= s;
			return *this;
		}
		template<typename U>
		Vector4<T> operator/(U s) const {
			return Vector4<T>(x / s, y / s, z / s, w / s);
		}
		Vector4<T> operator/(Vector4<T> v) const {
			return Vector4<T>(x / v.x, y / v.y, z / v.z, w / v.w);
		}
		template<typename U>
		Vector4<T>& operator/=(U s) {
			x /= s, y /= s, z /= s, w /= s;
			return *this;
		}
		float Norm() const {
			return x * x + y * y + z * z + w * w;
		}
		float Length() const {
			return std::sqrt(Norm());
		}
		Vector4<T>& Normalize() {
			float len = Length();
			if (len > 1e-8f) {
				operator/=(len);
			}
			else {
				x = 0;
				y = 0;
				z = 0;
				w = 0;
			}
			return *this;
		}
		Vector3<T> xyz() const {
			return Vector3<T>(x, y, z);
		}
		friend std::ostream& operator<<(std::ostream& os, const Vector4<T>& v) {
			return os << v.x << "," << v.y << "," << v.z << "," << v.w;
		}
		friend Vector4<T> operator*(const T& r, const Vector4<T>& v) {
			return v * r;
		}
	};

	template<typename T>
	inline T dotProduct(const Vector4<T>& a, const Vector4<T>& b) {
		return (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w);
	}

	template<typename T>
	inline Vector4<T> lerp(const Vector4<T>& a, const Vector4<T>& b, const float& t) {
		return a * (1 - t) + b * t;
	}

	typedef Vector4<float> Vector4f;
	typedef Vector4<int> Vector4i;

	template<typename T>
	inline Vector4<T> toVector4(const Vector3<T>& v) {
		return Vector4<T>(v.x, v.y, v.z, 1.0f);
	}

	class Matrixf2x2 {
	public:
		float m[2][2];
		Matrixf2x2() {
			m[0][0] = m[1][1] = 1.f;
			m[0][1] = m[1][0] = 0.f;
		}
		Matrixf2x2(float mat[2][2]) { memcpy(m, mat, 4 * sizeof(float)); }
		Matrixf2x2(float t00, float t01,
			float t10, float t11)
		{
			m[0][0] = t00, m[0][1] = t01;
			m[1][0] = t10, m[1][1] = t11;
		}

		template<typename T>
		Matrixf2x2(Vector2<T> v0, Vector2<T> v1) {
			m[0][0] = v0.x, m[0][1] = v1.x;
			m[1][0] = v0.y, m[1][1] = v1.y;
		}

		Matrixf2x2 operator+(const Matrixf2x2& m) const {
			Matrixf2x2 ans;
			for (int i = 0; i < 2; i++) {
				for (int j = 0; j < 2; j++) {
					ans.m[i][j] = this->m[i][j] + m.m[i][j];
				}
			}
			return ans;
		}

		template<typename T>
		Vector2<T> operator*(const Vector2<T>& v) const {
			return Vector2<T>(m[0][0] * v.x + m[0][1] * v.y,
						      m[1][0] * v.x + m[1][1] * v.y);
		}

		Matrixf2x2 operator*(const Matrixf2x2& m) const {
			Matrixf2x2 ans;
			for (int i = 0; i < 2; i++) {
				for (int j = 0; j < 2; j++) {
					ans.m[i][j] = this->m[i][0] * m.m[0][j] +
						this->m[i][1] * m.m[1][j];
				}
			}
			return ans;
		}

		Matrixf2x2 operator*(float s) const {
			Matrixf2x2 mat;
			for (int i = 0; i < 2; i++)
			{
				for (int j = 0; j < 2; j++)
				{
					mat.m[i][j] = m[i][j] * s;
				}
			}
			return mat;
		}

		friend std::ostream& operator<<(std::ostream& os, const Matrixf2x2& v) {
			return os << v.m[0][0] << " " << v.m[0][1] << std::endl
					  << v.m[1][0] << " " << v.m[1][1] << std::endl;
		}
	};

	inline float Matrix2x2Determinant(const Matrixf2x2& m) {
		float ans = m.m[0][0] * m.m[1][1] - m.m[0][1] * m.m[1][0];
		return ans;
	}

	class Matrixf3x3 {
	public:
		float m[3][3];
		Matrixf3x3() {
			m[0][0] = m[1][1] = m[2][2] = 1.f;
			m[0][1] = m[0][2] =
				m[1][0] = m[1][2] =
				m[2][0] = m[2][1] = 0.f;
		}
		Matrixf3x3(float mat[3][3]) { memcpy(m, mat, 9 * sizeof(float)); }
		Matrixf3x3(float t00, float t01, float t02,
			float t10, float t11, float t12,
			float t20, float t21, float t22)
		{
			m[0][0] = t00, m[0][1] = t01, m[0][2] = t02;
			m[1][0] = t10, m[1][1] = t11, m[1][2] = t12;
			m[2][0] = t20, m[2][1] = t21, m[2][2] = t22;
		}

		template<typename T>
		Matrixf3x3(Vector3<T> v0, Vector3<T> v1, Vector3<T> v2) {
			m[0][0] = v0.x, m[0][1] = v1.x, m[0][2] = v2.x;
			m[1][0] = v0.y, m[1][1] = v1.y, m[1][2] = v2.y;
			m[2][0] = v0.z, m[2][1] = v1.z, m[2][2] = v2.z;
		}

		Matrixf3x3 operator+(const Matrixf3x3& m) const {
			Matrixf3x3 ans;
			for (int i = 0; i < 3; i++) {
				for (int j = 0; j < 3; j++) {
					ans.m[i][j] = this->m[i][j] + m.m[i][j];
				}
			}
			return ans;
		}

		template<typename T>
		Vector3<T> operator*(const Vector3<T>& v) const {
			return Vector3<T>(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
				m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
				m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z);
		}

		Matrixf3x3 operator*(const Matrixf3x3& m) const {
			Matrixf3x3 ans;
			for (int i = 0; i < 3; i++) {
				for (int j = 0; j < 3; j++) {
					ans.m[i][j] = this->m[i][0] * m.m[0][j] +
						this->m[i][1] * m.m[1][j] +
						this->m[i][2] * m.m[2][j];
				}
			}
			return ans;
		}

		Matrixf3x3 operator*(float s) const {
			Matrixf3x3 mat;
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					mat.m[i][j] = m[i][j] * s;
				}
			}
			return mat;
		}

		friend std::ostream& operator<<(std::ostream& os, const Matrixf3x3& v) {
			return os << v.m[0][0] << " " << v.m[0][1] << " " << v.m[0][2] << std::endl
				<< v.m[1][0] << " " << v.m[1][1] << " " << v.m[1][2] << std::endl
				<< v.m[2][0] << " " << v.m[2][1] << " " << v.m[2][2] << std::endl;
		}
	};

	inline Matrixf2x2 Matrix3x3CMinor(const Matrixf3x3& mat, uint16_t row, uint16_t col) {
		float m[2][2];
		int m_row = 0;
		for (int i = 0; i < 3; i++) {
			if (i == row) { continue; }
			int m_col = 0;
			for (int j = 0; j < 3; j++) {
				if (j == col) { continue; }
				m[m_row][m_col] = mat.m[i][j];
				m_col++;
			}
			m_row++;
		}
		return Matrixf2x2(m);
	}

	inline float Matrix3x3Determinant(const Matrixf3x3& m) {
		return m.m[0][0] * m.m[1][1] * m.m[2][2] +
			m.m[0][1] * m.m[1][2] * m.m[2][0] +
			m.m[0][2] * m.m[1][0] * m.m[2][1] -
			m.m[0][2] * m.m[1][1] * m.m[2][0] -
			m.m[0][1] * m.m[1][0] * m.m[2][2] -
			m.m[0][0] * m.m[1][2] * m.m[2][1];

	}

	inline Matrixf3x3 Matrix3x3Transpose(const Matrixf3x3& m) {
		Matrixf3x3 mat(m.m[0][0], m.m[1][0], m.m[2][0],
					   m.m[0][1], m.m[1][1], m.m[2][1],
					   m.m[0][2], m.m[1][2], m.m[2][2]);
		return mat;
	}

	inline Matrixf3x3 Matrix3x3Inverse(const Matrixf3x3& m) {
		const float a00 = m.m[0][0], a01 = m.m[0][1], a02 = m.m[0][2];
		const float a10 = m.m[1][0], a11 = m.m[1][1], a12 = m.m[1][2];
		const float a20 = m.m[2][0], a21 = m.m[2][1], a22 = m.m[2][2];

		const float c00 =  (a11 * a22 - a12 * a21);
		const float c01 = -(a10 * a22 - a12 * a20);
		const float c02 =  (a10 * a21 - a11 * a20);

		const float det = a00 * c00 + a01 * c01 + a02 * c02;
		if (std::fabs(det) < 1e-8f) {
			return Matrixf3x3();
		}
		const float invDet = 1.0f / det;

		return Matrixf3x3(
			c00 * invDet, -(a01 * a22 - a02 * a21) * invDet,  (a01 * a12 - a02 * a11) * invDet,
			c01 * invDet,  (a00 * a22 - a02 * a20) * invDet, -(a00 * a12 - a02 * a10) * invDet,
			c02 * invDet, -(a00 * a21 - a01 * a20) * invDet,  (a00 * a11 - a01 * a10) * invDet
		);
	}

	inline Matrixf3x3 Matrix3x3Identity() {
		Matrixf3x3 m;
		return m;
	}

	class Matrixf4x4 {
	public:
		float m[4][4];
		Matrixf4x4(){
			m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.f;
			m[0][1] = m[0][2] = m[0][3] = 
			m[1][0] = m[1][2] = m[1][3] = 
			m[2][0] = m[2][1] = m[2][3] =
			m[3][0] = m[3][1] = m[3][2] = 0.f;
		}
		Matrixf4x4(float mat[4][4]) { memcpy(m, mat, 16 * sizeof(float)); }
		Matrixf4x4(float t00, float t01, float t02, float t03,
			float t10, float t11, float t12, float t13,
			float t20, float t21, float t22, float t23,
			float t30, float t31, float t32, float t33)
		{
			m[0][0] = t00, m[0][1] = t01, m[0][2] = t02, m[0][3] = t03;
			m[1][0] = t10, m[1][1] = t11, m[1][2] = t12, m[1][3] = t13;
			m[2][0] = t20, m[2][1] = t21, m[2][2] = t22, m[2][3] = t23;
			m[3][0] = t30, m[3][1] = t31, m[3][2] = t32, m[3][3] = t33;
		}
		template<typename T>
		Matrixf4x4(Vector4<T> v0, Vector4<T> v1, Vector4<T> v2, Vector4<T> v3) {
			m[0][0] = v0.x, m[0][1] = v1.x, m[0][2] = v2.x, m[0][3] = v3.x;
			m[1][0] = v0.y, m[1][1] = v1.y, m[1][2] = v2.y, m[1][3] = v3.y;
			m[2][0] = v0.z, m[2][1] = v1.z, m[2][2] = v2.z, m[2][3] = v3.z;
			m[3][0] = v0.w, m[3][1] = v1.w, m[3][2] = v2.w, m[3][3] = v3.w;
		}

		Matrixf4x4 operator+(const Matrixf4x4& m) const {
			Matrixf4x4 ans;
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++) {
					ans.m[i][j] = this->m[i][j] + m.m[i][j];
				}
			}
			return ans;
		}

		template<typename T>
		Vector4<T> operator*(const Vector4<T>& v) const {
			return Vector4<T>(m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w,
				m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w,
				m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w,
				m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w);
		}

		Matrixf4x4 operator*(const Matrixf4x4& m) const {
			Matrixf4x4 ans;
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++) {
					ans.m[i][j] = this->m[i][0] * m.m[0][j] +
						this->m[i][1] * m.m[1][j] +
						this->m[i][2] * m.m[2][j] +
						this->m[i][3] * m.m[3][j];
				}
			}
			return ans;
		}

		Matrixf4x4 operator*(float s) const {
			Matrixf4x4 mat;
			for (int i = 0; i < 4; i++)
			{
				for (int j = 0; j < 4; j++)
				{
					mat.m[i][j] = m[i][j] * s;
				}
			}
			return mat;
		}

		friend std::ostream& operator<<(std::ostream& os, const Matrixf4x4& v) {
			return os << v.m[0][0] << " " << v.m[0][1] << " " << v.m[0][2] << " " << v.m[0][3] << std::endl
				<< v.m[1][0] << " " << v.m[1][1] << " " << v.m[1][2] << " " << v.m[1][3] << std::endl
				<< v.m[2][0] << " " << v.m[2][1] << " " << v.m[2][2] << " " << v.m[2][3] << std::endl
				<< v.m[3][0] << " " << v.m[3][1] << " " << v.m[3][2] << " " << v.m[3][3] << std::endl;
		}
	};

	inline Matrixf3x3 Matrix4x4CMinor(const Matrixf4x4& mat, uint16_t row, uint16_t col) {
		float m[3][3];
		int m_row = 0;
		for (int i = 0; i < 4; i++) {
			if (i == row) { continue; }
			int m_col = 0;
			for (int j = 0; j < 4; j++) {
				if (j == col) { continue; }
				m[m_row][m_col] = mat.m[i][j];
				m_col++;
			}
			m_row++;
		}
		return Matrixf3x3(m);
	}

	inline Matrixf4x4 Matrix4x4Transpose(const Matrixf4x4& m) {
		Matrixf4x4 mat(m.m[0][0], m.m[1][0], m.m[2][0], m.m[3][0],
			m.m[0][1], m.m[1][1], m.m[2][1], m.m[3][1],
			m.m[0][2], m.m[1][2], m.m[2][2], m.m[3][2],
			m.m[0][3], m.m[1][3], m.m[2][3], m.m[3][3]);
		return mat;
	}
	
	inline float Matrix4x4Determinant(const Matrixf4x4& m) {
		const float s0 = m.m[0][0] * m.m[1][1] - m.m[1][0] * m.m[0][1];
		const float s1 = m.m[0][0] * m.m[1][2] - m.m[1][0] * m.m[0][2];
		const float s2 = m.m[0][0] * m.m[1][3] - m.m[1][0] * m.m[0][3];
		const float s3 = m.m[0][1] * m.m[1][2] - m.m[1][1] * m.m[0][2];
		const float s4 = m.m[0][1] * m.m[1][3] - m.m[1][1] * m.m[0][3];
		const float s5 = m.m[0][2] * m.m[1][3] - m.m[1][2] * m.m[0][3];

		const float c5 = m.m[2][2] * m.m[3][3] - m.m[3][2] * m.m[2][3];
		const float c4 = m.m[2][1] * m.m[3][3] - m.m[3][1] * m.m[2][3];
		const float c3 = m.m[2][1] * m.m[3][2] - m.m[3][1] * m.m[2][2];
		const float c2 = m.m[2][0] * m.m[3][3] - m.m[3][0] * m.m[2][3];
		const float c1 = m.m[2][0] * m.m[3][2] - m.m[3][0] * m.m[2][2];
		const float c0 = m.m[2][0] * m.m[3][1] - m.m[3][0] * m.m[2][1];

		return s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
	}

	inline Matrixf4x4 Matrix4x4Inverse(const Matrixf4x4& m) {
		const float a00 = m.m[0][0], a01 = m.m[0][1], a02 = m.m[0][2], a03 = m.m[0][3];
		const float a10 = m.m[1][0], a11 = m.m[1][1], a12 = m.m[1][2], a13 = m.m[1][3];
		const float a20 = m.m[2][0], a21 = m.m[2][1], a22 = m.m[2][2], a23 = m.m[2][3];
		const float a30 = m.m[3][0], a31 = m.m[3][1], a32 = m.m[3][2], a33 = m.m[3][3];

		const float s0 = a00 * a11 - a10 * a01;
		const float s1 = a00 * a12 - a10 * a02;
		const float s2 = a00 * a13 - a10 * a03;
		const float s3 = a01 * a12 - a11 * a02;
		const float s4 = a01 * a13 - a11 * a03;
		const float s5 = a02 * a13 - a12 * a03;

		const float c5 = a22 * a33 - a32 * a23;
		const float c4 = a21 * a33 - a31 * a23;
		const float c3 = a21 * a32 - a31 * a22;
		const float c2 = a20 * a33 - a30 * a23;
		const float c1 = a20 * a32 - a30 * a22;
		const float c0 = a20 * a31 - a30 * a21;

		const float det = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
		if (std::fabs(det) < 1e-8f) {
			return Matrixf4x4();
		}
		const float invDet = 1.0f / det;

		return Matrixf4x4(
			( a11 * c5 - a12 * c4 + a13 * c3) * invDet,
			(-a01 * c5 + a02 * c4 - a03 * c3) * invDet,
			( a31 * s5 - a32 * s4 + a33 * s3) * invDet,
			(-a21 * s5 + a22 * s4 - a23 * s3) * invDet,

			(-a10 * c5 + a12 * c2 - a13 * c1) * invDet,
			( a00 * c5 - a02 * c2 + a03 * c1) * invDet,
			(-a30 * s5 + a32 * s2 - a33 * s1) * invDet,
			( a20 * s5 - a22 * s2 + a23 * s1) * invDet,

			( a10 * c4 - a11 * c2 + a13 * c0) * invDet,
			(-a00 * c4 + a01 * c2 - a03 * c0) * invDet,
			( a30 * s4 - a31 * s2 + a33 * s0) * invDet,
			(-a20 * s4 + a21 * s2 - a23 * s0) * invDet,

			(-a10 * c3 + a11 * c1 - a12 * c0) * invDet,
			( a00 * c3 - a01 * c1 + a02 * c0) * invDet,
			(-a30 * s3 + a31 * s1 - a32 * s0) * invDet,
			( a20 * s3 - a21 * s1 + a22 * s0) * invDet
		);
	}

	inline Matrixf4x4 Matrix4x4RigidInverse(const Matrixf4x4& m) {
		const float tx = m.m[0][3], ty = m.m[1][3], tz = m.m[2][3];
		return Matrixf4x4(
			m.m[0][0], m.m[1][0], m.m[2][0], -(m.m[0][0] * tx + m.m[1][0] * ty + m.m[2][0] * tz),
			m.m[0][1], m.m[1][1], m.m[2][1], -(m.m[0][1] * tx + m.m[1][1] * ty + m.m[2][1] * tz),
			m.m[0][2], m.m[1][2], m.m[2][2], -(m.m[0][2] * tx + m.m[1][2] * ty + m.m[2][2] * tz),
			0.0f, 0.0f, 0.0f, 1.0f
		);
	}

	inline Matrixf4x4 Matrix4x4Identity() {
		Matrixf4x4 m;
		return m;
	}
}