#pragma once
#include <cmath>
#include <ostream>

struct Vec3 {
    float x, y, z;

    // Constructors
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vec3(float n): x(n), y(n), z(n) {}

    // Operator overloads
    Vec3 operator+(const Vec3& v) const { return {x+v.x, y+v.y, z+v.z}; }
    Vec3 operator-(const Vec3& v) const { return {x-v.x, y-v.y, z-v.z}; }
    Vec3 operator*(float s) const { return {x*s, y*s, z*s}; }
    Vec3 operator/(float s) const { return {x/s, y/s, z/s}; }

    Vec3& operator+=(const Vec3& v) { x+=v.x; y+=v.y; z+=v.z; return *this; }
    Vec3& operator-=(const Vec3& v) { x-=v.x; y-=v.y; z-=v.z; return *this; }
    Vec3& operator*=(float s) { x*=s; y*=s; z*=s; return *this; }

    // Dot and cross
    float dot(const Vec3& v) const { return x*v.x + y*v.y + z*v.z; }
    Vec3 cross(const Vec3& v) const {
        return { y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x };
    }

    // Length and normalization
    float length() const { return std::sqrt(dot(*this)); }
Vec3 normalized() const {
    float l = length();
    if (l > 1e-8f) { // avoid division by zero
        return *this / l;
    } else {
        return Vec3(0,0,0); // or just return *this
    }
}

    // Stream for debugging
    friend std::ostream& operator<<(std::ostream& os, const Vec3& v) {
        return os << "("<<v.x<<","<<v.y<<","<<v.z<<")";
    }
};
