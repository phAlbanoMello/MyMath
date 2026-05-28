#include "Vector3D.h"

struct Matrix3D {
private :
	float m[3][3];

public:

	Matrix3D() = default;
	
	//Construct matrices with floats
	Matrix3D(float m00, float m01, float m02,
			 float m10, float m11, float m12,
		     float m20, float m21, float m22) 
	{
		m[0][0] = m00; m[0][1] = m10; m[0][2] = m20;//The order of assignment follows the column-major order as for Lengyel's pattern.
		m[1][0] = m01; m[1][1] = m11; m[1][2] = m21;//This was missing in my previous implementation and led to matrices being transposed
		m[2][0] = m02; m[2][1] = m12; m[2][2] = m22;//when multiplied by identity matrices.
													
	}

	//Construct matrices with vectors
	Matrix3D(const Vector3D& rowA, const Vector3D& rowB, const Vector3D& rowC) {
		m[0][0] = rowA.x; m[0][1] = rowA.y; m[0][2] = rowA.z;
		m[1][0] = rowB.x; m[1][1] = rowB.y; m[1][2] = rowB.z;
		m[2][0] = rowC.x; m[2][1] = rowC.y; m[2][2] = rowC.z;
	}

	//Getting an element from a matrix using col and row indexes
	float& operator ()(int rowIndex, int colIndex) {
		return (m[colIndex][rowIndex]);
	}

	const float& operator ()(int rowIndex, int colIndex) const {
		return (m[colIndex][rowIndex]);
	}

	//Returns a Vec3D from the specified row
	Vector3D& operator [](int rowIndex) {
		return (*reinterpret_cast<Vector3D*>(m[rowIndex]));
		// reinterpret_cast forces the compiler to treat a memory address as if it were
		// a pointer to another type, without changing/converting or copying data. Here, the
		// address of the first element in row j is reinterpreted as a Vector3D*.
		// Dereferencing that pointer gives a reference to a Vector3D. This is only safe
		// if the memory layout matches exactly the layout of Vector3D.
	}

	const Vector3D& operator[](int j) const {
		return (*reinterpret_cast<const Vector3D*>(m[j]));
	}

	Matrix3D operator *(const Matrix3D& B) const {
		const Matrix3D& A = (*this);

		return (Matrix3D(
			A(0, 0) * B(0, 0) + A(0, 1) * B(1, 0) + A(0, 2) * B(2, 0),
			A(0, 0) * B(0, 1) + A(0, 1) * B(1, 1) + A(0, 2) * B(2, 1),
			A(0, 0) * B(0, 2) + A(0, 1) * B(1, 2) + A(0, 2) * B(2, 2),
			A(1, 0) * B(0, 0) + A(1, 1) * B(1, 0) + A(1, 2) * B(2, 0),
			A(1, 0) * B(0, 1) + A(1, 1) * B(1, 1) + A(1, 2) * B(2, 1),
			A(1, 0) * B(0, 2) + A(1, 1) * B(1, 2) + A(1, 2) * B(2, 2),
			A(2, 0) * B(0, 0) + A(2, 1) * B(1, 0) + A(2, 2) * B(2, 0),
			A(2, 0) * B(0, 1) + A(2, 1) * B(1, 1) + A(2, 2) * B(2, 1),
			A(2, 0) * B(0, 2) + A(2, 1) * B(1, 2) + A(2, 2) * B(2, 2)));
	}

	Vector3D operator *(const Vector3D& v) {
		Matrix3D& M = (*this);

		return(Vector3D(
			M(0, 0) * v.x + M(0, 1) * v.y + M(0, 2) * v.z,
			M(1, 0) * v.x + M(1, 1) * v.y + M(1, 2) * v.z,
			M(2, 0) * v.x + M(2, 1) * v.y + M(2, 2) * v.z));
	}
};

inline std::string MToString(const Matrix3D& m) {
	std::ostringstream oss;
	oss << "(" << m[0][0] << ", " << m[0][1] << ", " << m[0][2] << ")" << std::endl;
	oss << "(" << m[1][0] << ", " << m[1][1] << ", " << m[1][2] << ")" << std::endl;
	oss << "(" << m[2][0] << ", " << m[2][1] << ", " << m[2][2] << ")" << std::endl;
	return oss.str();
}