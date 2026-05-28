#pragma once
#include <sstream>
#include <string>

struct Vector3D {
    float x, y, z;

    Vector3D() = default;

    Vector3D(float a, float b, float c) {
        x = a, y = b, z = c;
    }


    //Indexing
    //Allows treating the Vector3D as an array so we can iterate through its components and access them with []
    float& operator [](int i) {
        return ((&x)[i]); 
    }
    const float& operator[](int i) const {
        return ((&x)[i]);
    }

    //Scalar multiplication and assignment
    Vector3D& operator *=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return (*this);
    }

    //Scalar division
    //Turning the incoming value into a fraction and then multiplying for each component is way more efficient than dividing 3 times
    Vector3D& operator /= (float s) {
        s = 1.0f / s;  
        x *= s;
        y *= s;
        z *= s;
        return (*this);
    }

    Vector3D& operator +=(const Vector3D& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return (*this);
    }

    Vector3D& operator -=(const Vector3D& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return (*this);
    }
};

//Vector scalar multiplication
inline Vector3D operator * (const Vector3D& v, float s) {
    return (Vector3D(v.x * s, v.y * s, v.z * s));
}

//Vector division
inline Vector3D operator / (const Vector3D& v, float s) {
    s = 1.0f / s;
    return (Vector3D(v.x * s, v.y * s, v.z * s));
}

//Vector negation
inline Vector3D operator - (const Vector3D& v) {
    return (Vector3D(-v.x, -v.y, -v.z));
}

//The magniture is the square root of the sum of each squared component
inline float Magnitude(const Vector3D& v) {
    return (sqrt(v.x * v.x + v.y * v.y + v.z * v.z));
}

//The normalized vector is the same vector divided by it's magnitude
inline Vector3D Normalize(const Vector3D& v) {
    return (v / Magnitude(v));
}

//Vector addition
inline Vector3D operator + (const Vector3D& a, const Vector3D& b) {
    return (Vector3D(a.x + b.x, a.y + b.y, a.z + b.z));
}

//Vector subtraction
inline Vector3D operator - (const Vector3D& a, const Vector3D& b) {
    return (Vector3D(a.x - b.x, a.y - b.y, a.z - b.z));
}

//Multiplication between vectors
inline Vector3D operator * (const Vector3D& a, const Vector3D& b) {
    return (Vector3D(a.x * b.x, a.y * b.y, a.z * b.z));
}

//Division between vectors
inline Vector3D operator / (const Vector3D& a, const Vector3D& b) {
    return Vector3D(a.x/b.x, a.y/b.y, a.z/b.z);
}

inline std::string ToString(const Vector3D& v) {
    std::ostringstream oss;
    oss << "(" << v.x << ", " << v.y << ", " << v.z << ")";
    return oss.str();
}
