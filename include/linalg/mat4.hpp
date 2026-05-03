#pragma once
#include "vec3.hpp"
#include <array>
#include <cmath>

struct Mat4 {
    std::array<float,16> data;

    // Default constructor - initialize to identity
    Mat4() : data{
        1, 0, 0, 0,  // column 0
        0, 1, 0, 0,  // column 1
        0, 0, 1, 0,  // column 2
        0, 0, 0, 1   // column 3
    } {}

    static Mat4 identity() {
        return Mat4{};
    }

    // Matrix multiplication
    Mat4 operator*(const Mat4& o) const {
        Mat4 r{};
        for(int c=0;c<4;c++)
            for(int r_=0;r_<4;r_++){
                r.data[c*4+r_] = 0;
                for(int k=0;k<4;k++)
                    r.data[c*4+r_] += data[k*4+r_] * o.data[c*4+k];
            }
        return r;
    }

    // Transform Vec3 (assumes w=1)
    Vec3 operator*(const Vec3& v) const {
        return {
            data[0]*v.x + data[4]*v.y + data[8]*v.z + data[12],
            data[1]*v.x + data[5]*v.y + data[9]*v.z + data[13],
            data[2]*v.x + data[6]*v.y + data[10]*v.z + data[14]
        };
    }

    // Translation helper
    static Mat4 translate(const Vec3& t){
        Mat4 m{};
        m.data[12]=t.x; m.data[13]=t.y; m.data[14]=t.z;
        return m;
    }

    // Scaling
    static Mat4 scale(const Vec3& s){
        Mat4 m{};
        m.data[0]=s.x; m.data[5]=s.y; m.data[10]=s.z;
        return m;
    }

    // Rotation around axis (angle in radians)
    static Mat4 rotate(float angle, const Vec3& axis){
        Mat4 m{};
        Vec3 a = axis.normalized();
        float c = std::cos(angle), s = std::sin(angle), t=1-c;
        float x=a.x, y=a.y, z=a.z;

        m.data[0]=t*x*x + c;   m.data[4]=t*x*y - s*z; m.data[8]=t*x*z + s*y;
        m.data[1]=t*x*y + s*z; m.data[5]=t*y*y + c;   m.data[9]=t*y*z - s*x;
        m.data[2]=t*x*z - s*y; m.data[6]=t*y*z + s*x; m.data[10]=t*z*z + c;

        return m;
    }
};