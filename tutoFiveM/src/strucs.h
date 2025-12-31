#pragma once
#include <windows.h>
#include "../ext/SimpleMath.h"


int width = GetSystemMetrics(0);
int height = GetSystemMetrics(1);
struct Vec2 {
    float x;
    float y;
};



using namespace DirectX::SimpleMath;

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3 operator+(const Vec3& in) const {
        return { x + in.x, y + in.y, z + in.z };
    }
    Vec3 operator-(const Vec3& in) const {
        return { x - in.x, y - in.y, z - in.z };
    }
    Vec3 operator*(float scalar) const {
        return { x * scalar, y * scalar, z * scalar };
    }
    bool world_to_screen(const Matrix& view_matrix, Vec2& out)
    {
        auto v = view_matrix.Transpose();
        Vector4 vec_x, vec_y, vec_z;
        vec_x = Vector4(v._21, v._22, v._23, v._24);
        vec_y = Vector4(v._31, v._32, v._33, v._34);
        vec_z = Vector4(v._41, v._42, v._43, v._44);

        Vec3 screen_pos = {
            (vec_x.x * x) + (vec_x.y * y) + (vec_x.z * z) + vec_x.w,
            (vec_y.x * x) + (vec_y.y * y) + (vec_y.z * z) + vec_y.w,
            (vec_z.x * x) + (vec_z.y * y) + (vec_z.z * z) + vec_z.w
        };

        if (screen_pos.z <= 0.001f)
            return false;

        screen_pos.z = 1.0f / screen_pos.z;
        screen_pos.x *= screen_pos.z;
        screen_pos.y *= screen_pos.z;

        float x_temp = width / 2.0f;
        float y_temp = height / 2.0f;

        out.x = x_temp + 0.5f * screen_pos.x * width + 0.5f;
        out.y = y_temp - 0.5f * screen_pos.y * height + 0.5f;

        return true;
    }
    const Vec3 Transform(Matrix* mIn) {
        Vec3 vOut{};
        vOut.x = x * mIn->_11 + y * mIn->_21 + z * mIn->_31 + 1.f * mIn->_41;
        vOut.y = x * mIn->_12 + y * mIn->_22 + z * mIn->_32 + 1.f * mIn->_42;
        vOut.z = x * mIn->_13 + y * mIn->_23 + z * mIn->_33 + 1.f * mIn->_43;
        return vOut;
    }
};
