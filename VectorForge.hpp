//VectorForge advanced vector math library
//Build 0.4.5 nightly
//Copyright (c) 2026 StellarWorks/Xada Engine
//
//SPDX-License-Identifier: GPL-3.0-only
//
//This program is free software: you can redistribute it and/or modify
//it under the terms of version 3 of the GNU General Public License as
//published by the Free Software Foundation.
//
//This program is distributed in the hope that it will be useful,
//but WITHOUT ANY WARRANTY; without even the implied warranty of
//MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
//GNU General Public License for more details.
//
//You should have received a copy of the GNU General Public License
//along with this program. If not, see <https://www.gnu.org/licenses/>.
//
//COMMERCIAL LICENSING
//This software is distributed under the GNU General Public License
//version 3. The copyright holder reserves the right to license it
//under separate commercial terms; no such licence is granted except
//by written agreement with the copyright holder.

#pragma once
#include <immintrin.h>
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <utility>

#ifndef __AVX2__
#error "VectorForge requires AVX2 and FMA3. Set /arch:AVX2 (MSVC) or -mavx2 -mfma (GCC/Clang)."
#endif

#if !defined(_MSC_VER) && !defined(__FMA__)
#error "VectorForge requires FMA3. Add -mfma (GCC/Clang)."
#endif

#if defined(__has_include)
#  if __has_include(<DirectXMath.h>)
#    include <type_traits>
#    include <DirectXMath.h>
#    define XMATH_IO 1
#  endif
#endif

namespace VFX {
    //Nothing in this library is comparable: every type deletes its
    //comparison operators, because none of these answer a yes/no question
    //about a whole vector.

    //=====================================================================
    // STORAGE VECTORS
    // When performing vector operations with a scalar input, the scalar is
    // always applied to the vector, NEVER the other way around. This is
    // enforced by the language: the scalar operators are members, so the
    // vector must be the left operand.
    // 
    // <= is the splat operator, which will fill a vector with the given
    // value. On the register types it broadcasts to every lane.
    //  
    // The alias structs are anonymous, which is a compiler extension
    // rather than ISO C++. The standard has no grammar for a struct
    // declared inside a union with no member name. MSVC, GCC and Clang
    // all accept it; only -pedantic-errors rejects it. Naming the members would
    // be conforming, but it costs being able to address member aliases directly.
    // 
    // Reading through a different alias than the one written is well
    // defined here: all three are standard-layout structs with the same
    // member sequence, so the common initial sequence rule covers every
    // member.
    // 
    // + - * go through types of the same width unsigned, so overflow wraps 
    // like AVXI4 instead of being undefined. Lanes stay signed, 
    // the sum converts back on assignment.
    //=====================================================================
    #pragma region Storage_Vectors
    //Float2 type
    struct float2 {
        union {
            struct { float x, y; };
            struct { float u, v; };
            struct { float Width, Height; };
        };

        #ifdef XMATH_IO
        float2(const DirectX::XMFLOAT2& Source) { x = Source.x; y = Source.y; }
        explicit operator DirectX::XMFLOAT2() const { return DirectX::XMFLOAT2(x, y); }
        #endif

        //Vector-vector
        float2 operator+(const float2 Second) const {
            float2 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            return Result;
        }
        float2 operator-(const float2 Second) const {
            float2 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            return Result;
        }
        float2 operator*(const float2 Second) const {
            float2 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            return Result;
        }
        float2 operator/(const float2 Second) const {
            float2 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            return Result;
        }

        //Vector-scalar
        float2 operator+(const float Second) const {
            float2 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            return Result;
        }
        float2 operator-(const float Second) const {
            float2 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            return Result;
        }
        float2 operator*(const float Second) const {
            float2 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            return Result;
        }
        float2 operator/(const float Second) const {
            float2 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            return Result;
        }

        //Splat
        float2& operator<=(const float Second) {
            x = Second;
            y = Second;
            return *this;
        }

        //Negate
        float2 operator-() const { return float2(-x, -y); }

        bool operator==(const float2&) const = delete;
        bool operator!=(const float2&) const = delete;
        bool operator<(const float2&) const = delete;
        bool operator>(const float2&) const = delete;
        bool operator>=(const float2&) const = delete;
        bool operator<=>(const float2&) const = delete;

        float2(float X, float Y) { x = X; y = Y; }
        float2() { x = 0.f; y = 0.f; }
    };
    //Float3 type
    struct float3 {
        union {
            struct { float x, y, z; };
            struct { float r, g, b; };
            struct { float Width, Height, Depth; };
        };

        #ifdef XMATH_IO
        float3(const DirectX::XMFLOAT3& Source) { x = Source.x; y = Source.y; z = Source.z; }
        explicit operator DirectX::XMFLOAT3() const { return DirectX::XMFLOAT3(x, y, z); }
        #endif

        //Vector-vector
        float3 operator+(const float3 Second) const {
            float3 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            Result.z = z + Second.z;
            return Result;
        }
        float3 operator-(const float3 Second) const {
            float3 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            Result.z = z - Second.z;
            return Result;
        }
        float3 operator*(const float3 Second) const {
            float3 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            Result.z = z * Second.z;
            return Result;
        }
        float3 operator/(const float3 Second) const {
            float3 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            return Result;
        }

        //Vector-scalar
        float3 operator+(const float Second) const {
            float3 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            Result.z = z + Second;
            return Result;
        }
        float3 operator-(const float Second) const {
            float3 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            Result.z = z - Second;
            return Result;
        }
        float3 operator*(const float Second) const {
            float3 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            Result.z = z * Second;
            return Result;
        }
        float3 operator/(const float Second) const {
            float3 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            return Result;
        }

        //Splat
        float3& operator<=(const float Second) {
            x = Second;
            y = Second;
            z = Second;
            return *this;
        }

        //Negate
        float3 operator-() const { return float3(-x, -y, -z); }

        bool operator==(const float3&) const = delete;
        bool operator!=(const float3&) const = delete;
        bool operator<(const float3&) const = delete;
        bool operator>(const float3&) const = delete;
        bool operator>=(const float3&) const = delete;
        bool operator<=>(const float3&) const = delete;

        float3(float X, float Y, float Z) { x = X; y = Y; z = Z; }
        float3() { x = 0.f; y = 0.f; z = 0.f; }
    };
    //Float4 type
    struct alignas(16) float4 {
        union {
            struct { float x, y, z, w; };
            struct { float r, g, b, a; };
        };

        #ifdef XMATH_IO
        float4(const DirectX::XMFLOAT4& Source) { x = Source.x; y = Source.y; z = Source.z; w = Source.w; }
        explicit operator DirectX::XMFLOAT4() const { return DirectX::XMFLOAT4(x, y, z, w); }
        #endif

        //Vector-vector
        float4 operator+(const float4 Second) const {
            float4 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            Result.z = z + Second.z;
            Result.w = w + Second.w;
            return Result;
        }
        float4 operator-(const float4 Second) const {
            float4 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            Result.z = z - Second.z;
            Result.w = w - Second.w;
            return Result;
        }
        float4 operator*(const float4 Second) const {
            float4 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            Result.z = z * Second.z;
            Result.w = w * Second.w;
            return Result;
        }
        float4 operator/(const float4 Second) const {
            float4 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            Result.w = w / Second.w;
            return Result;
        }

        //Vector-scalar
        float4 operator+(const float Second) const {
            float4 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            Result.z = z + Second;
            Result.w = w + Second;
            return Result;
        }
        float4 operator-(const float Second) const {
            float4 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            Result.z = z - Second;
            Result.w = w - Second;
            return Result;
        }
        float4 operator*(const float Second) const {
            float4 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            Result.z = z * Second;
            Result.w = w * Second;
            return Result;
        }
        float4 operator/(const float Second) const {
            float4 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            Result.w = w / Second;
            return Result;
        }

        //Splat
        float4& operator<=(const float Second) {
            x = Second;
            y = Second;
            z = Second;
            w = Second;
            return *this;
        }

        //Negate
        float4 operator-() const { return float4(-x, -y, -z, -w); }

        bool operator==(const float4&) const = delete;
        bool operator!=(const float4&) const = delete;
        bool operator<(const float4&) const = delete;
        bool operator>(const float4&) const = delete;
        bool operator>=(const float4&) const = delete;
        bool operator<=>(const float4&) const = delete;

        float4(float X, float Y, float Z, float W) { x = X; y = Y; z = Z; w = W; }
        float4() { x = 0.f; y = 0.f; z = 0.f; w = 0.f; }
    };
    //Float8 type
    struct alignas(32) float8 {
        float Data[8] = { 0.0f };

        //Vector-vector
        float8 operator+(const float8 Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] + Second.Data[Index];
            }
            return Result;
        }
        float8 operator-(const float8 Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] - Second.Data[Index];
            }
            return Result;
        }
        float8 operator*(const float8 Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] * Second.Data[Index];
            }
            return Result;
        }
        float8 operator/(const float8 Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] / Second.Data[Index];
            }
            return Result;
        }

        //Vector-scalar
        float8 operator+(const float Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] + Second;
            }
            return Result;
        }
        float8 operator-(const float Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] - Second;
            }
            return Result;
        }
        float8 operator*(const float Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] * Second;
            }
            return Result;
        }
        float8 operator/(const float Second) const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] / Second;
            }
            return Result;
        }

        //Splat
        float8& operator<=(const float Second) {
            for (size_t Index = 0; Index < 8; Index++) {
                Data[Index] = Second;
            }
            return *this;
        }

        //Negate
        float8 operator-() const {
            float8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = -Data[Index];
            }
            return Result;
        }

        bool operator==(const float8&) const = delete;
        bool operator!=(const float8&) const = delete;
        bool operator<(const float8&) const = delete;
        bool operator>(const float8&) const = delete;
        bool operator>=(const float8&) const = delete;
        bool operator<=>(const float8&) const = delete;
    };

    //Double2 type
    struct double2 {
        union {
            struct { double x, y; };
            struct { double u, v; };
            struct { double Width, Height; };
        };

        //Vector-vector
        double2 operator+(const double2 Second) const {
            double2 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            return Result;
        }
        double2 operator-(const double2 Second) const {
            double2 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            return Result;
        }
        double2 operator*(const double2 Second) const {
            double2 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            return Result;
        }
        double2 operator/(const double2 Second) const {
            double2 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            return Result;
        }

        //Vector-scalar
        double2 operator+(const double Second) const {
            double2 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            return Result;
        }
        double2 operator-(const double Second) const {
            double2 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            return Result;
        }
        double2 operator*(const double Second) const {
            double2 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            return Result;
        }
        double2 operator/(const double Second) const {
            double2 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            return Result;
        }

        //Splat
        double2& operator<=(const double Second) {
            x = Second;
            y = Second;
            return *this;
        }

        //Negate
        double2 operator-() const { return double2(-x, -y); }

        bool operator==(const double2&) const = delete;
        bool operator!=(const double2&) const = delete;
        bool operator<(const double2&) const = delete;
        bool operator>(const double2&) const = delete;
        bool operator>=(const double2&) const = delete;
        bool operator<=>(const double2&) const = delete;

        double2(double X, double Y) { x = X; y = Y; }
        double2() { x = 0.; y = 0.; }
    };
    //Double3 type
    struct double3 {
        union {
            struct { double x, y, z; };
            struct { double r, g, b; };
            struct { double Width, Height, Depth; };
        };

        //Vector-vector
        double3 operator+(const double3 Second) const {
            double3 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            Result.z = z + Second.z;
            return Result;
        }
        double3 operator-(const double3 Second) const {
            double3 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            Result.z = z - Second.z;
            return Result;
        }
        double3 operator*(const double3 Second) const {
            double3 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            Result.z = z * Second.z;
            return Result;
        }
        double3 operator/(const double3 Second) const {
            double3 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            return Result;
        }

        //Vector-scalar
        double3 operator+(const double Second) const {
            double3 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            Result.z = z + Second;
            return Result;
        }
        double3 operator-(const double Second) const {
            double3 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            Result.z = z - Second;
            return Result;
        }
        double3 operator*(const double Second) const {
            double3 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            Result.z = z * Second;
            return Result;
        }
        double3 operator/(const double Second) const {
            double3 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            return Result;
        }

        //Splat
        double3& operator<=(const double Second) {
            x = Second;
            y = Second;
            z = Second;
            return *this;
        }

        //Negate
        double3 operator-() const { return double3(-x, -y, -z); }

        bool operator==(const double3&) const = delete;
        bool operator!=(const double3&) const = delete;
        bool operator<(const double3&) const = delete;
        bool operator>(const double3&) const = delete;
        bool operator>=(const double3&) const = delete;
        bool operator<=>(const double3&) const = delete;

        double3(double X, double Y, double Z) { x = X; y = Y; z = Z; }
        double3() { x = 0.; y = 0.; z = 0.; }
    };
    //Double4 type
    struct alignas(32) double4 {
        union {
            struct { double x, y, z, w; };
            struct { double r, g, b, a; };
        };

        //Vector-vector
        double4 operator+(const double4 Second) const {
            double4 Result;
            Result.x = x + Second.x;
            Result.y = y + Second.y;
            Result.z = z + Second.z;
            Result.w = w + Second.w;
            return Result;
        }
        double4 operator-(const double4 Second) const {
            double4 Result;
            Result.x = x - Second.x;
            Result.y = y - Second.y;
            Result.z = z - Second.z;
            Result.w = w - Second.w;
            return Result;
        }
        double4 operator*(const double4 Second) const {
            double4 Result;
            Result.x = x * Second.x;
            Result.y = y * Second.y;
            Result.z = z * Second.z;
            Result.w = w * Second.w;
            return Result;
        }
        double4 operator/(const double4 Second) const {
            double4 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            Result.w = w / Second.w;
            return Result;
        }

        //Vector-scalar
        double4 operator+(const double Second) const {
            double4 Result;
            Result.x = x + Second;
            Result.y = y + Second;
            Result.z = z + Second;
            Result.w = w + Second;
            return Result;
        }
        double4 operator-(const double Second) const {
            double4 Result;
            Result.x = x - Second;
            Result.y = y - Second;
            Result.z = z - Second;
            Result.w = w - Second;
            return Result;
        }
        double4 operator*(const double Second) const {
            double4 Result;
            Result.x = x * Second;
            Result.y = y * Second;
            Result.z = z * Second;
            Result.w = w * Second;
            return Result;
        }
        double4 operator/(const double Second) const {
            double4 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            Result.w = w / Second;
            return Result;
        }

        //Splat
        double4& operator<=(const double Second) {
            x = Second;
            y = Second;
            z = Second;
            w = Second;
            return *this;
        }

        //Negate
        double4 operator-() const { return double4(-x, -y, -z, -w); }

        bool operator==(const double4&) const = delete;
        bool operator!=(const double4&) const = delete;
        bool operator<(const double4&) const = delete;
        bool operator>(const double4&) const = delete;
        bool operator>=(const double4&) const = delete;
        bool operator<=>(const double4&) const = delete;

        double4(double X, double Y, double Z, double W) { x = X; y = Y; z = Z; w = W; }
        double4() { x = 0.; y = 0.; z = 0.; w = 0.; }
    };

    //Int2 type
    struct int2 {
        union {
            struct { int64_t x, y; };
            struct { int64_t u, v; };
            struct { int64_t Width, Height; };
        };

        //Vector-vector
        int2 operator+(const int2 Second) const {
            int2 Result;
            Result.x = uint64_t(x) + Second.x;
            Result.y = uint64_t(y) + Second.y;
            return Result;
        }
        int2 operator-(const int2 Second) const {
            int2 Result;
            Result.x = uint64_t(x) - Second.x;
            Result.y = uint64_t(y) - Second.y;
            return Result;
        }
        int2 operator*(const int2 Second) const {
            int2 Result;
            Result.x = uint64_t(x) * Second.x;
            Result.y = uint64_t(y) * Second.y;
            return Result;
        }
        int2 operator/(const int2 Second) const {
            int2 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            return Result;
        }

        //Vector-scalar
        int2 operator+(const int64_t Second) const {
            int2 Result;
            Result.x = uint64_t(x) + Second;
            Result.y = uint64_t(y) + Second;
            return Result;
        }
        int2 operator-(const int64_t Second) const {
            int2 Result;
            Result.x = uint64_t(x) - Second;
            Result.y = uint64_t(y) - Second;
            return Result;
        }
        int2 operator*(const int64_t Second) const {
            int2 Result;
            Result.x = uint64_t(x) * Second;
            Result.y = uint64_t(y) * Second;
            return Result;
        }
        int2 operator/(const int64_t Second) const {
            int2 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            return Result;
        }

        //Splat
        int2& operator<=(const int64_t Second) {
            x = Second;
            y = Second;
            return *this;
        }

        bool operator==(const int2&) const = delete;
        bool operator!=(const int2&) const = delete;
        bool operator<(const int2&) const = delete;
        bool operator>(const int2&) const = delete;
        bool operator>=(const int2&) const = delete;
        bool operator<=>(const int2&) const = delete;

        int2(int64_t X, int64_t Y) { x = X; y = Y; }
        int2() { x = 0; y = 0; }
    };
    //Int3 type
    struct int3 {
        union {
            struct { int64_t x, y, z; };
            struct { int64_t r, g, b; };
            struct { int64_t Width, Height, Depth; };
        };

        //Vector-vector
        int3 operator+(const int3 Second) const {
            int3 Result;
            Result.x = uint64_t(x) + Second.x;
            Result.y = uint64_t(y) + Second.y;
            Result.z = uint64_t(z) + Second.z;
            return Result;
        }
        int3 operator-(const int3 Second) const {
            int3 Result;
            Result.x = uint64_t(x) - Second.x;
            Result.y = uint64_t(y) - Second.y;
            Result.z = uint64_t(z) - Second.z;
            return Result;
        }
        int3 operator*(const int3 Second) const {
            int3 Result;
            Result.x = uint64_t(x) * Second.x;
            Result.y = uint64_t(y) * Second.y;
            Result.z = uint64_t(z) * Second.z;
            return Result;
        }
        int3 operator/(const int3 Second) const {
            int3 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            return Result;
        }

        //Vector-scalar
        int3 operator+(const int64_t Second) const {
            int3 Result;
            Result.x = uint64_t(x) + Second;
            Result.y = uint64_t(y) + Second;
            Result.z = uint64_t(z) + Second;
            return Result;
        }
        int3 operator-(const int64_t Second) const {
            int3 Result;
            Result.x = uint64_t(x) - Second;
            Result.y = uint64_t(y) - Second;
            Result.z = uint64_t(z) - Second;
            return Result;
        }
        int3 operator*(const int64_t Second) const {
            int3 Result;
            Result.x = uint64_t(x) * Second;
            Result.y = uint64_t(y) * Second;
            Result.z = uint64_t(z) * Second;
            return Result;
        }
        int3 operator/(const int64_t Second) const {
            int3 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            return Result;
        }

        //Splat
        int3& operator<=(const int64_t Second) {
            x = Second;
            y = Second;
            z = Second;
            return *this;
        }

        bool operator==(const int3&) const = delete;
        bool operator!=(const int3&) const = delete;
        bool operator<(const int3&) const = delete;
        bool operator>(const int3&) const = delete;
        bool operator>=(const int3&) const = delete;
        bool operator<=>(const int3&) const = delete;

        int3(int64_t X, int64_t Y, int64_t Z) { x = X; y = Y; z = Z; }
        int3() { x = 0; y = 0; z = 0; }
    };
    //Int4 type
    struct alignas(32) int4 {
        union {
            struct { int64_t x, y, z, w; };
            struct { int64_t r, g, b, a; };
        };

        //Vector-vector
        int4 operator+(const int4 Second) const {
            int4 Result;
            Result.x = uint64_t(x) + Second.x;
            Result.y = uint64_t(y) + Second.y;
            Result.z = uint64_t(z) + Second.z;
            Result.w = uint64_t(w) + Second.w;
            return Result;
        }
        int4 operator-(const int4 Second) const {
            int4 Result;
            Result.x = uint64_t(x) - Second.x;
            Result.y = uint64_t(y) - Second.y;
            Result.z = uint64_t(z) - Second.z;
            Result.w = uint64_t(w) - Second.w;
            return Result;
        }
        int4 operator*(const int4 Second) const {
            int4 Result;
            Result.x = uint64_t(x) * Second.x;
            Result.y = uint64_t(y) * Second.y;
            Result.z = uint64_t(z) * Second.z;
            Result.w = uint64_t(w) * Second.w;
            return Result;
        }
        int4 operator/(const int4 Second) const {
            int4 Result;
            Result.x = x / Second.x;
            Result.y = y / Second.y;
            Result.z = z / Second.z;
            Result.w = w / Second.w;
            return Result;
        }

        //Vector-scalar
        int4 operator+(const int64_t Second) const {
            int4 Result;
            Result.x = uint64_t(x) + Second;
            Result.y = uint64_t(y) + Second;
            Result.z = uint64_t(z) + Second;
            Result.w = uint64_t(w) + Second;
            return Result;
        }
        int4 operator-(const int64_t Second) const {
            int4 Result;
            Result.x = uint64_t(x) - Second;
            Result.y = uint64_t(y) - Second;
            Result.z = uint64_t(z) - Second;
            Result.w = uint64_t(w) - Second;
            return Result;
        }
        int4 operator*(const int64_t Second) const {
            int4 Result;
            Result.x = uint64_t(x) * Second;
            Result.y = uint64_t(y) * Second;
            Result.z = uint64_t(z) * Second;
            Result.w = uint64_t(w) * Second;
            return Result;
        }
        int4 operator/(const int64_t Second) const {
            int4 Result;
            Result.x = x / Second;
            Result.y = y / Second;
            Result.z = z / Second;
            Result.w = w / Second;
            return Result;
        }

        //Splat
        int4& operator<=(const int64_t Second) {
            x = Second;
            y = Second;
            z = Second;
            w = Second;
            return *this;
        }

        bool operator==(const int4&) const = delete;
        bool operator!=(const int4&) const = delete;
        bool operator<(const int4&) const = delete;
        bool operator>(const int4&) const = delete;
        bool operator>=(const int4&) const = delete;
        bool operator<=>(const int4&) const = delete;

        int4(int64_t X, int64_t Y, int64_t Z, int64_t W) { x = X; y = Y; z = Z; w = W; }
        int4() { x = 0; y = 0; z = 0; w = 0; }
    };
    //Int8 type
    struct alignas(32) int8 {
        int32_t Data[8] = { 0 };

        //Vector-vector
        int8 operator+(const int8 Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) + Second.Data[Index];
            }
            return Result;
        }
        int8 operator-(const int8 Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) - Second.Data[Index];
            }
            return Result;
        }
        int8 operator*(const int8 Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) * Second.Data[Index];
            }
            return Result;
        }
        int8 operator/(const int8 Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] / Second.Data[Index];
            }
            return Result;
        }

        //Vector-scalar
        int8 operator+(const int32_t Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) + Second;
            }
            return Result;
        }
        int8 operator-(const int32_t Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) - Second;
            }
            return Result;
        }
        int8 operator*(const int32_t Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = uint32_t(Data[Index]) * Second;
            }
            return Result;
        }
        int8 operator/(const int32_t Second) const {
            int8 Result;
            for (size_t Index = 0; Index < 8; Index++) {
                Result.Data[Index] = Data[Index] / Second;
            }
            return Result;
        }

        //Splat
        int8& operator<=(const int32_t Second) {
            for (size_t Index = 0; Index < 8; Index++) {
                Data[Index] = Second;
            }
            return *this;
        }

        bool operator==(const int8&) const = delete;
        bool operator!=(const int8&) const = delete;
        bool operator<(const int8&) const = delete;
        bool operator>(const int8&) const = delete;
        bool operator>=(const int8&) const = delete;
        bool operator<=>(const int8&) const = delete;
    };
    //Int16 type
    struct alignas(32) int16 {
        int16_t Data[16] = { 0 };

        //Vector-vector
        int16 operator+(const int16 Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] + Second.Data[Index];
            }
            return Result;
        }
        int16 operator-(const int16 Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] - Second.Data[Index];
            }
            return Result;
        }
        int16 operator*(const int16 Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] * Second.Data[Index];
            }
            return Result;
        }
        int16 operator/(const int16 Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] / Second.Data[Index];
            }
            return Result;
        }

        //Vector-scalar
        int16 operator+(const int16_t Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] + Second;
            }
            return Result;
        }
        int16 operator-(const int16_t Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] - Second;
            }
            return Result;
        }
        int16 operator*(const int16_t Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] * Second;
            }
            return Result;
        }
        int16 operator/(const int16_t Second) const {
            int16 Result = { 0 };
            for (size_t Index = 0; Index < 16; Index++) {
                Result.Data[Index] = Data[Index] / Second;
            }
            return Result;
        }

        //Splat
        int16& operator<=(const int16_t Second) {
            for (size_t Index = 0; Index < 16; Index++) {
                Data[Index] = Second;
            }
            return *this;
        }

        bool operator==(const int16&) const = delete;
        bool operator!=(const int16&) const = delete;
        bool operator<(const int16&) const = delete;
        bool operator>(const int16&) const = delete;
        bool operator>=(const int16&) const = delete;
        bool operator<=>(const int16&) const = delete;
    };
    //Int32 type
    struct alignas(32) int32 {
        int8_t Data[32] = { 0 };

        //Vector-vector
        int32 operator+(const int32 Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] + Second.Data[Index];
            }
            return Result;
        }
        int32 operator-(const int32 Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] - Second.Data[Index];
            }
            return Result;
        }
        int32 operator*(const int32 Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] * Second.Data[Index];
            }
            return Result;
        }
        int32 operator/(const int32 Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] / Second.Data[Index];
            }
            return Result;
        }

        //Vector-scalar
        int32 operator+(const int8_t Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] + Second;
            }
            return Result;
        }
        int32 operator-(const int8_t Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] - Second;
            }
            return Result;
        }
        int32 operator*(const int8_t Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] * Second;
            }
            return Result;
        }
        int32 operator/(const int8_t Second) const {
            int32 Result = { 0 };
            for (size_t Index = 0; Index < 32; Index++) {
                Result.Data[Index] = Data[Index] / Second;
            }
            return Result;
        }

        //Splat
        int32& operator<=(const int8_t Second) {
            for (size_t Index = 0; Index < 32; Index++) {
                Data[Index] = Second;
            }
            return *this;
        }

        bool operator==(const int32&) const = delete;
        bool operator!=(const int32&) const = delete;
        bool operator<(const int32&) const = delete;
        bool operator>(const int32&) const = delete;
        bool operator>=(const int32&) const = delete;
        bool operator<=>(const int32&) const = delete;
    };
    #pragma endregion

    //=====================================================================
    // REGISTER VECTORS
    //
    // Each wraps one 128/256-bit register in a struct rather than aliasing the
    // intrinsic type directly. A bare __m128/256 cannot portably carry
    // operators: MSVC declares it as a union, so overloads are legal,
    // while GCC and Clang declare it as a builtin vector type where
    // "First + Second" already means something and an overload is
    // ill-formed. Wrapping makes the operators legal everywhere and lets
    // the deleted comparisons actually apply.
    //
    // Same bytes, same register. Reach through .Raw for any intrinsic
    // this header does not wrap.
    //
    // The integer types are split by lane count to match the storage
    // structs: AVXI4 <-> int4, AVXI8 <-> int8, and so on. A 256-bit
    // integer register carries no lane width of its own, so the width has
    // to live in the type: _mm256_add_epi32 and _mm256_add_epi16 read the
    // same 32 bytes and give different answers. Putting it in the type is
    // also what makes Store() unambiguous, since a return type cannot be
    // overloaded on.
    //=====================================================================
    #pragma region Register_Vectors
    //AVXF3 type, 3 floats
    struct alignas(16) AVXF3 {
        //W is UNSPECIFIED for this type!
        __m128 Raw;
        AVXF3() = default;
        AVXF3(__m128 Source) : Raw(Source) {}
        explicit operator __m128() const { return Raw; }

        //Lane reads. Lane 0 is already a scalar float; the others cost one shuffle.
        //No w(): it is unspecified for this type.
        float x() const { return _mm_cvtss_f32(Raw); }
        float y() const { return _mm_cvtss_f32(_mm_shuffle_ps(Raw, Raw, _MM_SHUFFLE(1, 1, 1, 1))); }
        float z() const { return _mm_cvtss_f32(_mm_shuffle_ps(Raw, Raw, _MM_SHUFFLE(2, 2, 2, 2))); }

        //Single vector
        AVXF3 operator-() const { return { _mm_xor_ps(Raw, _mm_set1_ps(-0.0f)) }; }

        //Vector-vector
        AVXF3 operator+(const AVXF3& Second) const { return { _mm_add_ps(Raw, Second.Raw) }; }
        AVXF3& operator+=(const AVXF3& Second) { Raw = _mm_add_ps(Raw, Second.Raw); return *this; }
        AVXF3 operator-(const AVXF3& Second) const { return { _mm_sub_ps(Raw, Second.Raw) }; }
        AVXF3 operator*(const AVXF3& Second) const { return { _mm_mul_ps(Raw, Second.Raw) }; }
        AVXF3 operator/(const AVXF3& Second) const { return { _mm_div_ps(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXF3 operator+(const float Second) const { return { _mm_add_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF3 operator-(const float Second) const { return { _mm_sub_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF3 operator*(const float Second) const { return { _mm_mul_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF3 operator/(const float Second) const { return { _mm_div_ps(Raw, _mm_set1_ps(Second)) }; }

        //Splat
        AVXF3& operator<=(const float Second) {
            Raw = _mm_set1_ps(Second);
            return *this;
        }

        bool operator==(const AVXF3&) const = delete;
        bool operator!=(const AVXF3&) const = delete;
        bool operator<(const AVXF3&) const = delete;
        bool operator>(const AVXF3&) const = delete;
        bool operator>=(const AVXF3&) const = delete;
        bool operator<=>(const AVXF3&) const = delete;
    };
    //AVXF4 type, 4 floats
    struct alignas(16) AVXF4 {
        __m128 Raw;
        AVXF4() = default;
        AVXF4(__m128 Source) : Raw(Source) {}
        explicit operator __m128() const { return Raw; }

        //Lane reads. Lane 0 is already a scalar float; the others cost one shuffle.
        float x() const { return _mm_cvtss_f32(Raw); }
        float y() const { return _mm_cvtss_f32(_mm_shuffle_ps(Raw, Raw, _MM_SHUFFLE(1, 1, 1, 1))); }
        float z() const { return _mm_cvtss_f32(_mm_shuffle_ps(Raw, Raw, _MM_SHUFFLE(2, 2, 2, 2))); }
        float w() const { return _mm_cvtss_f32(_mm_shuffle_ps(Raw, Raw, _MM_SHUFFLE(3, 3, 3, 3))); }

        //Single vector
        AVXF4 operator-() const { return { _mm_xor_ps(Raw, _mm_set1_ps(-0.0f)) }; }

        //Vector-vector
        AVXF4 operator+(const AVXF4& Second) const { return { _mm_add_ps(Raw, Second.Raw) }; }
        AVXF4& operator+=(const AVXF4& Second) { Raw = _mm_add_ps(Raw, Second.Raw); return *this; }
        AVXF4 operator-(const AVXF4& Second) const { return { _mm_sub_ps(Raw, Second.Raw) }; }
        AVXF4 operator*(const AVXF4& Second) const { return { _mm_mul_ps(Raw, Second.Raw) }; }
        AVXF4 operator/(const AVXF4& Second) const { return { _mm_div_ps(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXF4 operator+(const float Second) const { return { _mm_add_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF4 operator-(const float Second) const { return { _mm_sub_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF4 operator*(const float Second) const { return { _mm_mul_ps(Raw, _mm_set1_ps(Second)) }; }
        AVXF4 operator/(const float Second) const { return { _mm_div_ps(Raw, _mm_set1_ps(Second)) }; }

        //Splat
        AVXF4& operator<=(const float Second) {
            Raw = _mm_set1_ps(Second);
            return *this;
        }

        bool operator==(const AVXF4&) const = delete;
        bool operator!=(const AVXF4&) const = delete;
        bool operator<(const AVXF4&) const = delete;
        bool operator>(const AVXF4&) const = delete;
        bool operator>=(const AVXF4&) const = delete;
        bool operator<=>(const AVXF4&) const = delete;
    };
    //AVXF8 type, 8 floats
    struct alignas(32) AVXF8 {
        __m256 Raw;

        //Lane read, Index 0-7 checked at compile time. Lanes 4-7 first take the
        //upper 128-bit half, then every lane but the first in its half is shuffled down.
        template <int Index>
        float Lane() const {
            static_assert((Index >= 0) && (Index < 8), "AVXF8 has lanes 0-7");
            __m128 Half;
            if constexpr (Index < 4) {
                Half = _mm256_castps256_ps128(Raw);
            }
            else {
                Half = _mm256_extractf128_ps(Raw, 1);
            }
            constexpr int Slot = (Index % 4);
            return _mm_cvtss_f32(_mm_shuffle_ps(Half, Half, _MM_SHUFFLE(Slot, Slot, Slot, Slot)));
        }

        //Vector-vector
        AVXF8 operator+(const AVXF8& Second) const { return { _mm256_add_ps(Raw, Second.Raw) }; }
        AVXF8& operator+=(const AVXF8& Second) { Raw = _mm256_add_ps(Raw, Second.Raw); return *this; }
        AVXF8 operator-(const AVXF8& Second) const { return { _mm256_sub_ps(Raw, Second.Raw) }; }
        AVXF8 operator*(const AVXF8& Second) const { return { _mm256_mul_ps(Raw, Second.Raw) }; }
        AVXF8 operator/(const AVXF8& Second) const { return { _mm256_div_ps(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXF8 operator+(const float Second) const { return { _mm256_add_ps(Raw, _mm256_set1_ps(Second)) }; }
        AVXF8 operator-(const float Second) const { return { _mm256_sub_ps(Raw, _mm256_set1_ps(Second)) }; }
        AVXF8 operator*(const float Second) const { return { _mm256_mul_ps(Raw, _mm256_set1_ps(Second)) }; }
        AVXF8 operator/(const float Second) const { return { _mm256_div_ps(Raw, _mm256_set1_ps(Second)) }; }

        //Splat
        AVXF8& operator<=(const float Second) {
            Raw = _mm256_set1_ps(Second);
            return *this;
        }

        bool operator==(const AVXF8&) const = delete;
        bool operator!=(const AVXF8&) const = delete;
        bool operator<(const AVXF8&) const = delete;
        bool operator>(const AVXF8&) const = delete;
        bool operator>=(const AVXF8&) const = delete;
        bool operator<=>(const AVXF8&) const = delete;
    };
    //AVXD4 type, 4 doubles
    struct alignas(32) AVXD4 {
        __m256d Raw;

        //Lane reads. x and z are the low double of each 128-bit half, y and w the high one.
        double x() const { return _mm_cvtsd_f64(_mm256_castpd256_pd128(Raw)); }
        double y() const {
            const __m128d Lower = _mm256_castpd256_pd128(Raw);
            return _mm_cvtsd_f64(_mm_unpackhi_pd(Lower, Lower));
        }
        double z() const { return _mm_cvtsd_f64(_mm256_extractf128_pd(Raw, 1)); }
        double w() const {
            const __m128d Upper = _mm256_extractf128_pd(Raw, 1);
            return _mm_cvtsd_f64(_mm_unpackhi_pd(Upper, Upper));
        }

        //Vector-vector
        AVXD4 operator+(const AVXD4& Second) const { return { _mm256_add_pd(Raw, Second.Raw) }; }
        AVXD4& operator+=(const AVXD4& Second) { Raw = _mm256_add_pd(Raw, Second.Raw); return *this; }
        AVXD4 operator-(const AVXD4& Second) const { return { _mm256_sub_pd(Raw, Second.Raw) }; }
        AVXD4 operator*(const AVXD4& Second) const { return { _mm256_mul_pd(Raw, Second.Raw) }; }
        AVXD4 operator/(const AVXD4& Second) const { return { _mm256_div_pd(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXD4 operator+(const double Second) const { return { _mm256_add_pd(Raw, _mm256_set1_pd(Second)) }; }
        AVXD4 operator-(const double Second) const { return { _mm256_sub_pd(Raw, _mm256_set1_pd(Second)) }; }
        AVXD4 operator*(const double Second) const { return { _mm256_mul_pd(Raw, _mm256_set1_pd(Second)) }; }
        AVXD4 operator/(const double Second) const { return { _mm256_div_pd(Raw, _mm256_set1_pd(Second)) }; }

        //Splat
        AVXD4& operator<=(const double Second) {
            Raw = _mm256_set1_pd(Second);
            return *this;
        }

        bool operator==(const AVXD4&) const = delete;
        bool operator!=(const AVXD4&) const = delete;
        bool operator<(const AVXD4&) const = delete;
        bool operator>(const AVXD4&) const = delete;
        bool operator>=(const AVXD4&) const = delete;
        bool operator<=>(const AVXD4&) const = delete;
    };

    //AVXI4 type, 4 int64s
    struct alignas(32) AVXI4 {
        __m256i Raw;

        //Lane reads. x and z are the low 64 bits of each 128-bit half, y and w the high 64.
        int64_t x() const { return _mm_cvtsi128_si64(_mm256_castsi256_si128(Raw)); }
        int64_t y() const { return _mm_extract_epi64(_mm256_castsi256_si128(Raw), 1); }
        int64_t z() const { return _mm_cvtsi128_si64(_mm256_extracti128_si256(Raw, 1)); }
        int64_t w() const { return _mm_extract_epi64(_mm256_extracti128_si256(Raw, 1), 1); }

        //Vector-vector
        AVXI4 operator+(const AVXI4& Second) const { return { _mm256_add_epi64(Raw, Second.Raw) }; }
        AVXI4 operator-(const AVXI4& Second) const { return { _mm256_sub_epi64(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXI4 operator+(const int64_t Second) const {
            return { _mm256_add_epi64(Raw, _mm256_set1_epi64x(static_cast<long long>(Second))) };
        }
        AVXI4 operator-(const int64_t Second) const {
            return { _mm256_sub_epi64(Raw, _mm256_set1_epi64x(static_cast<long long>(Second))) };
        }

        //Bitwise
        AVXI4 operator&(const AVXI4& Second) const { return { _mm256_and_si256(Raw, Second.Raw) }; }
        AVXI4 operator|(const AVXI4& Second) const { return { _mm256_or_si256(Raw, Second.Raw) }; }
        AVXI4 operator^(const AVXI4& Second) const { return { _mm256_xor_si256(Raw, Second.Raw) }; }

        //Splat
        AVXI4& operator<=(const int64_t Second) {
            Raw = _mm256_set1_epi64x(static_cast<long long>(Second));
            return *this;
        }

        //64-bit lane multiply needs AVX-512DQ. No integer divide exists at
        //any lane width, in any generation.
        AVXI4 operator*(const AVXI4) const = delete;
        AVXI4 operator*(const int64_t) const = delete;
        AVXI4 operator/(const AVXI4) const = delete;
        AVXI4 operator/(const int64_t) const = delete;

        bool operator==(const AVXI4&) const = delete;
        bool operator!=(const AVXI4&) const = delete;
        bool operator<(const AVXI4&) const = delete;
        bool operator>(const AVXI4&) const = delete;
        bool operator>=(const AVXI4&) const = delete;
        bool operator<=>(const AVXI4&) const = delete;
    };
    //AVXI8 type, 8 int32s
    struct alignas(32) AVXI8 {
        __m256i Raw;

        //Lane read, Index 0-7 checked at compile time.
        template <int Index>
        int32_t Lane() const {
            static_assert((Index >= 0) && (Index < 8), "AVXI8 has lanes 0-7");
            __m128i Half;
            if constexpr (Index < 4) {
                Half = _mm256_castsi256_si128(Raw);
            }
            else {
                Half = _mm256_extracti128_si256(Raw, 1);
            }
            return _mm_extract_epi32(Half, (Index % 4));
        }

        //Vector-vector
        AVXI8 operator+(const AVXI8& Second) const { return { _mm256_add_epi32(Raw, Second.Raw) }; }
        AVXI8 operator-(const AVXI8& Second) const { return { _mm256_sub_epi32(Raw, Second.Raw) }; }
        AVXI8 operator*(const AVXI8& Second) const { return { _mm256_mullo_epi32(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXI8 operator+(const int32_t Second) const {
            return { _mm256_add_epi32(Raw, _mm256_set1_epi32(static_cast<int>(Second))) };
        }
        AVXI8 operator-(const int32_t Second) const {
            return { _mm256_sub_epi32(Raw, _mm256_set1_epi32(static_cast<int>(Second))) };
        }
        AVXI8 operator*(const int32_t Second) const {
            return { _mm256_mullo_epi32(Raw, _mm256_set1_epi32(static_cast<int>(Second))) };
        }

        //Bitwise
        AVXI8 operator&(const AVXI8& Second) const { return { _mm256_and_si256(Raw, Second.Raw) }; }
        AVXI8 operator|(const AVXI8& Second) const { return { _mm256_or_si256(Raw, Second.Raw) }; }
        AVXI8 operator^(const AVXI8& Second) const { return { _mm256_xor_si256(Raw, Second.Raw) }; }

        //Splat
        AVXI8& operator<=(const int32_t Second) {
            Raw = _mm256_set1_epi32(static_cast<int>(Second));
            return *this;
        }

        //No integer divide exists.
        AVXI8 operator/(const AVXI8) const = delete;
        AVXI8 operator/(const int32_t) const = delete;
        bool operator==(const AVXI8&) const = delete;
        bool operator!=(const AVXI8&) const = delete;
        bool operator<(const AVXI8&) const = delete;
        bool operator>(const AVXI8&) const = delete;
        bool operator>=(const AVXI8&) const = delete;
        bool operator<=>(const AVXI8&) const = delete;
    };
    //AVXI16 type, 16 int16s
    struct alignas(32) AVXI16 {
        __m256i Raw;

        //Lane read, Index 0-15 checked at compile time. The extract zero-fills the
        //upper 16 bits, so the cast back to int16_t restores the sign.
        template <int Index>
        int16_t Lane() const {
            static_assert((Index >= 0) && (Index < 16), "AVXI16 has lanes 0-15");
            __m128i Half;
            if constexpr (Index < 8) {
                Half = _mm256_castsi256_si128(Raw);
            }
            else {
                Half = _mm256_extracti128_si256(Raw, 1);
            }
            return static_cast<int16_t>(_mm_extract_epi16(Half, (Index % 8)));
        }

        //Vector-vector
        AVXI16 operator+(const AVXI16& Second) const { return { _mm256_add_epi16(Raw, Second.Raw) }; }
        AVXI16 operator-(const AVXI16& Second) const { return { _mm256_sub_epi16(Raw, Second.Raw) }; }
        AVXI16 operator*(const AVXI16& Second) const { return { _mm256_mullo_epi16(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXI16 operator+(const int16_t Second) const { return { _mm256_add_epi16(Raw, _mm256_set1_epi16(Second)) }; }
        AVXI16 operator-(const int16_t Second) const { return { _mm256_sub_epi16(Raw, _mm256_set1_epi16(Second)) }; }
        AVXI16 operator*(const int16_t Second) const { return { _mm256_mullo_epi16(Raw, _mm256_set1_epi16(Second)) }; }

        //Bitwise
        AVXI16 operator&(const AVXI16& Second) const { return { _mm256_and_si256(Raw, Second.Raw) }; }
        AVXI16 operator|(const AVXI16& Second) const { return { _mm256_or_si256(Raw, Second.Raw) }; }
        AVXI16 operator^(const AVXI16& Second) const { return { _mm256_xor_si256(Raw, Second.Raw) }; }

        //Splat
        AVXI16& operator<=(const int16_t Second) {
            Raw = _mm256_set1_epi16(Second);
            return *this;
        }

        //No integer divide exists.
        AVXI16 operator/(const AVXI16) const = delete;
        AVXI16 operator/(const int16_t) const = delete;

        bool operator==(const AVXI16&) const = delete;
        bool operator!=(const AVXI16&) const = delete;
        bool operator<(const AVXI16&) const = delete;
        bool operator>(const AVXI16&) const = delete;
        bool operator>=(const AVXI16&) const = delete;
        bool operator<=>(const AVXI16&) const = delete;
    };
    //AVXI32 type, 32 int8s
    struct alignas(32) AVXI32 {
        __m256i Raw;

        //Lane read, Index 0-31 checked at compile time. The extract zero-fills the
        //upper 24 bits, so the cast back to int8_t restores the sign.
        template <int Index>
        int8_t Lane() const {
            static_assert((Index >= 0) && (Index < 32), "AVXI32 has lanes 0-31");
            __m128i Half;
            if constexpr (Index < 16) {
                Half = _mm256_castsi256_si128(Raw);
            }
            else {
                Half = _mm256_extracti128_si256(Raw, 1);
            }
            return static_cast<int8_t>(_mm_extract_epi8(Half, (Index % 16)));
        }

        //Vector-vector
        AVXI32 operator+(const AVXI32& Second) const { return { _mm256_add_epi8(Raw, Second.Raw) }; }
        AVXI32 operator-(const AVXI32& Second) const { return { _mm256_sub_epi8(Raw, Second.Raw) }; }

        //Vector-scalar
        AVXI32 operator+(const int8_t Second) const { return { _mm256_add_epi8(Raw, _mm256_set1_epi8(Second)) }; }
        AVXI32 operator-(const int8_t Second) const { return { _mm256_sub_epi8(Raw, _mm256_set1_epi8(Second)) }; }

        //Bitwise
        AVXI32 operator&(const AVXI32& Second) const { return { _mm256_and_si256(Raw, Second.Raw) }; }
        AVXI32 operator|(const AVXI32& Second) const { return { _mm256_or_si256(Raw, Second.Raw) }; }
        AVXI32 operator^(const AVXI32& Second) const { return { _mm256_xor_si256(Raw, Second.Raw) }; }

        //Splat
        AVXI32& operator<=(const int8_t Second) {
            Raw = _mm256_set1_epi8(Second);
            return *this;
        }

        //8-bit lane multiply does not exist in any AVX generation. No
        //integer divide exists either.
        AVXI32 operator*(const AVXI32) const = delete;
        AVXI32 operator*(const int8_t) const = delete;
        AVXI32 operator/(const AVXI32) const = delete;
        AVXI32 operator/(const int8_t) const = delete;

        bool operator==(const AVXI32&) const = delete;
        bool operator!=(const AVXI32&) const = delete;
        bool operator<(const AVXI32&) const = delete;
        bool operator>(const AVXI32&) const = delete;
        bool operator>=(const AVXI32&) const = delete;
        bool operator<=>(const AVXI32&) const = delete;
    };
    #pragma endregion

    //=====================================================================
    // LOAD / STORE
    //
    // Storage vectors hold values in memory; register vectors hold them in
    // a 128 or 256-bit register and carry the SIMD instructions. Move between them
    // with LoadAVX and StoreAVX.
    //
    // Every storage type that fills a whole register carries aligned types,
    // so the aligned intrinsics are safe on all of these.
    //=====================================================================
    #pragma region Load_Store
    //Loads a float3
    inline AVXF3 LoadAVX(const float3& Source) {
        return { _mm_setr_ps(Source.x, Source.y, Source.z, 0.0f) };
    }
    //Loads a float4
    inline AVXF4 LoadAVX(const float4& Source) {
        return { _mm_load_ps(&Source.x) };
    }
    //Loads a float8
    inline AVXF8 LoadAVX(const float8& Source) {
        return { _mm256_load_ps(reinterpret_cast<const float*>(&Source.Data)) };
    }
    //Loads a double4
    inline AVXD4 LoadAVX(const double4& Source) {
        return { _mm256_load_pd(reinterpret_cast<const double*>(&Source)) };
    }
    //Loads an int4
    inline AVXI4 LoadAVX(const int4& Source) {
        return { _mm256_load_si256(reinterpret_cast<const __m256i*>(&Source)) };
    }
    //Loads an int8
    inline AVXI8 LoadAVX(const int8& Source) {
        return { _mm256_load_si256(reinterpret_cast<const __m256i*>(&Source.Data)) };
    }
    //Loads an int16
    inline AVXI16 LoadAVX(const int16& Source) {
        return { _mm256_load_si256(reinterpret_cast<const __m256i*>(&Source)) };
    }
    //Loads an int32
    inline AVXI32 LoadAVX(const int32& Source) {
        return { _mm256_load_si256(reinterpret_cast<const __m256i*>(&Source)) };
    }

    //Two AVXF4 -> one AVXF8
    inline AVXF8 Combine(const AVXF4& Lower, const AVXF4& Upper) {
        return { _mm256_insertf128_ps(_mm256_castps128_ps256(Lower.Raw), Upper.Raw, 1) };
    }

    //Builds an AVXF8 from two float4's
    inline AVXF8 LoadAVX(const float4& A, const float4& B) {
        return Combine(LoadAVX(A), LoadAVX(B));
    }
    //Builds an AVXF8 from four float2's. Each float2 is one 64-bit load;
    //float2 has no alignment requirement, and these loads need none.
    inline AVXF8 LoadAVX(const float2& A, const float2& B, const float2& C, const float2& D) {
        __m128 Lower = _mm_loadl_pi(_mm_setzero_ps(), reinterpret_cast<const __m64*>(&A.x));
        Lower = _mm_loadh_pi(Lower, reinterpret_cast<const __m64*>(&B.x));
        __m128 Upper = _mm_loadl_pi(_mm_setzero_ps(), reinterpret_cast<const __m64*>(&C.x));
        Upper = _mm_loadh_pi(Upper, reinterpret_cast<const __m64*>(&D.x));
        return Combine(AVXF4{ Lower }, AVXF4{ Upper });
    }
    //Builds an AVXD4 from two double2's. double2 is not 16-aligned, so the
    //loads are unaligned.
    inline AVXD4 LoadAVX(const double2& A, const double2& B) {
        const __m128d Lower = _mm_loadu_pd(&A.x);
        const __m128d Upper = _mm_loadu_pd(&B.x);
        return { _mm256_insertf128_pd(_mm256_castpd128_pd256(Lower), Upper, 1) };
    }

    //Store a float3
    inline float3 StoreAVX(const AVXF3& Source) {
        alignas(16) float Temp[4];
        _mm_store_ps(Temp, Source.Raw);
        return { Temp[0], Temp[1], Temp[2] };
    }
    //Store a float4
    inline float4 StoreAVX(const AVXF4& Source) {
        float4 Result;
        _mm_store_ps(&Result.x, Source.Raw);
        return Result;
    }
    //Store a float8
    inline float8 StoreAVX(const AVXF8& Source) {
        float8 Result;
        _mm256_store_ps(Result.Data, Source.Raw);
        return Result;
    }
    //Store a double4
    inline double4 StoreAVX(const AVXD4& Source) {
        double4 Result;
        _mm256_store_pd(&Result.x, Source.Raw);
        return Result;
    }
    //Store an int4
    inline int4 StoreAVX(const AVXI4& Source) {
        int4 Result;
        _mm256_store_si256(reinterpret_cast<__m256i*>(&Result), Source.Raw);
        return Result;
    }
    //Store an int8
    inline int8 StoreAVX(const AVXI8& Source) {
        int8 Result;
        _mm256_store_si256(reinterpret_cast<__m256i*>(&Result.Data), Source.Raw);
        return Result;
    }
    //Store an int16
    inline int16 StoreAVX(const AVXI16& Source) {
        int16 Result;
        _mm256_store_si256(reinterpret_cast<__m256i*>(&Result), Source.Raw);
        return Result;
    }
    //Store an int32
    inline int32 StoreAVX(const AVXI32& Source) {
        int32 Result;
        _mm256_store_si256(reinterpret_cast<__m256i*>(&Result), Source.Raw);
        return Result;
    }

    //One AVXF8 -> two AVXF4
    inline void Split(const AVXF8& Source, AVXF4& Lower, AVXF4& Upper) {
        Lower = { _mm256_castps256_ps128(Source.Raw) };
        Upper = { _mm256_extractf128_ps(Source.Raw, 1) };
    }
    #pragma endregion

    //=====================================================================
    // GEOMETRY - storage vectors
    //
    // Plain scalar code acting on ONE vector at a time. Normalize,
    // Reflect and the Distance family assume well-conditioned inputs -
    // a malformed vector is the caller's problem.
    //=====================================================================
    #pragma region Storage_Geometry
    inline float DotProduct(const float2& First, const float2& Second) {
        return First.x * Second.x + First.y * Second.y;
    }
    inline float DotProduct(const float3& First, const float3& Second) {
        return First.x * Second.x + First.y * Second.y + First.z * Second.z;
    }
    inline float DotProduct(const float4& First, const float4& Second) {
        return First.x * Second.x + First.y * Second.y + First.z * Second.z + First.w * Second.w;
    }
    inline double DotProduct(const double2& First, const double2& Second) {
        return First.x * Second.x + First.y * Second.y;
    }
    inline double DotProduct(const double3& First, const double3& Second) {
        return First.x * Second.x + First.y * Second.y + First.z * Second.z;
    }
    inline double DotProduct(const double4& First, const double4& Second) {
        return First.x * Second.x + First.y * Second.y + First.z * Second.z + First.w * Second.w;
    }

    inline float3 CrossProduct(const float3& A, const float3& B) {
        return {
            A.y * B.z - A.z * B.y,
            A.z * B.x - A.x * B.z,
            A.x * B.y - A.y * B.x
        };
    }
    inline double3 CrossProduct(const double3& A, const double3& B) {
        return {
            A.y * B.z - A.z * B.y,
            A.z * B.x - A.x * B.z,
            A.x * B.y - A.y * B.x
        };
    }

    inline float LengthSquared(const float2& Source) { return DotProduct(Source, Source); }
    inline float LengthSquared(const float3& Source) { return DotProduct(Source, Source); }
    inline float LengthSquared(const float4& Source) { return DotProduct(Source, Source); }
    inline double LengthSquared(const double2& Source) { return DotProduct(Source, Source); }
    inline double LengthSquared(const double3& Source) { return DotProduct(Source, Source); }
    inline double LengthSquared(const double4& Source) { return DotProduct(Source, Source); }

    inline float Length(const float2& Source) { return std::sqrt(LengthSquared(Source)); }
    inline float Length(const float3& Source) { return std::sqrt(LengthSquared(Source)); }
    inline float Length(const float4& Source) { return std::sqrt(LengthSquared(Source)); }
    inline double Length(const double2& Source) { return std::sqrt(LengthSquared(Source)); }
    inline double Length(const double3& Source) { return std::sqrt(LengthSquared(Source)); }
    inline double Length(const double4& Source) { return std::sqrt(LengthSquared(Source)); }

    inline float2 Normalize(const float2& Source) { return Source / Length(Source); }
    inline float3 Normalize(const float3& Source) { return Source / Length(Source); }
    inline float4 Normalize(const float4& Source) { return Source / Length(Source); }
    inline double2 Normalize(const double2& Source) { return Source / Length(Source); }
    inline double3 Normalize(const double3& Source) { return Source / Length(Source); }
    inline double4 Normalize(const double4& Source) { return Source / Length(Source); }

    inline float DistanceSquared(const float2& First, const float2& Second) { return LengthSquared(First - Second); }
    inline float DistanceSquared(const float3& First, const float3& Second) { return LengthSquared(First - Second); }
    inline float DistanceSquared(const float4& First, const float4& Second) { return LengthSquared(First - Second); }
    inline double DistanceSquared(const double2& First, const double2& Second) { return LengthSquared(First - Second); }
    inline double DistanceSquared(const double3& First, const double3& Second) { return LengthSquared(First - Second); }
    inline double DistanceSquared(const double4& First, const double4& Second) { return LengthSquared(First - Second); }

    inline float Distance(const float2& First, const float2& Second) { return Length(First - Second); }
    inline float Distance(const float3& First, const float3& Second) { return Length(First - Second); }
    inline float Distance(const float4& First, const float4& Second) { return Length(First - Second); }
    inline double Distance(const double2& First, const double2& Second) { return Length(First - Second); }
    inline double Distance(const double3& First, const double3& Second) { return Length(First - Second); }
    inline double Distance(const double4& First, const double4& Second) { return Length(First - Second); }

    inline float2 Lerp(const float2& A, const float2& B, const float Amount) {
        return A + ((B - A) * Amount);
    }
    inline float3 Lerp(const float3& A, const float3& B, const float Amount) {
        return A + ((B - A) * Amount);
    }
    inline float4 Lerp(const float4& A, const float4& B, const float Amount) {
        return A + ((B - A) * Amount);
    }
    inline double2 Lerp(const double2& A, const double2& B, const double Amount) {
        return A + ((B - A) * Amount);
    }
    inline double3 Lerp(const double3& A, const double3& B, const double Amount) {
        return A + ((B - A) * Amount);
    }
    inline double4 Lerp(const double4& A, const double4& B, const double Amount) {
        return A + ((B - A) * Amount);
    }

    inline float2 Reflect(const float2& Incident, const float2& SurfaceNormal) {
        return Incident - (SurfaceNormal * (2.0f * DotProduct(Incident, SurfaceNormal)));
    }
    inline float3 Reflect(const float3& Incident, const float3& SurfaceNormal) {
        return Incident - (SurfaceNormal * (2.0f * DotProduct(Incident, SurfaceNormal)));
    }
    inline double2 Reflect(const double2& Incident, const double2& SurfaceNormal) {
        return Incident - (SurfaceNormal * (2.0 * DotProduct(Incident, SurfaceNormal)));
    }
    inline double3 Reflect(const double3& Incident, const double3& SurfaceNormal) {
        return Incident - (SurfaceNormal * (2.0 * DotProduct(Incident, SurfaceNormal)));
    }
    #pragma endregion

    //=====================================================================
    // PER-LANE MATHS - register vectors
    //
    // Every function here acts on all lanes at once and returns a full
    // register.
    //
    // HorizontalSum is provided for the cases where you need
    // to collapse a register, but it is a reduction and costs accordingly
    // - keep it out of inner loops.
    //=====================================================================
    #pragma region Register_Maths
    //Float-128, float3
    inline AVXF3 SquareRoot(const AVXF3& Source) { return { _mm_sqrt_ps(Source.Raw) }; }
    inline AVXF3 Minimum(const AVXF3& A, const AVXF3& B) { return { _mm_min_ps(A.Raw, B.Raw) }; }
    inline AVXF3 Maximum(const AVXF3& A, const AVXF3& B) { return { _mm_max_ps(A.Raw, B.Raw) }; }
    inline AVXF3 AbsoluteValue(const AVXF3& Source) { return { _mm_andnot_ps(_mm_set1_ps(-0.0f), Source.Raw) }; }
    inline AVXF3 Negate(const AVXF3& Source) { return { _mm_xor_ps(Source.Raw, _mm_set1_ps(-0.0f)) }; }
    inline AVXF3 Floor(const AVXF3& Source) { return { _mm_floor_ps(Source.Raw) }; }
    inline AVXF3 Ceiling(const AVXF3& Source) { return { _mm_ceil_ps(Source.Raw) }; }
    inline AVXF3 RoundNearest(const AVXF3& Source) {
        return { _mm_round_ps(Source.Raw, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC) };
    }
    inline AVXF3 Truncate(const AVXF3& Source) {
        return { _mm_round_ps(Source.Raw, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC) };
    }
    inline AVXF3 Clamp(const AVXF3& Source, const AVXF3& Min, const AVXF3& Max) {
        const AVXF3 Bounded = Maximum(Source, Min);
        return Minimum(Bounded, Max);
    }
    inline AVXF3 Lerp(const AVXF3& A, const AVXF3& B, const float Amount) {
        const AVXF3 Difference = B - A;
        return { _mm_fmadd_ps(Difference.Raw, _mm_set1_ps(Amount), A.Raw) };
    }

    //Float4
    inline AVXF4 SquareRoot(const AVXF4& Source) { return { _mm_sqrt_ps(Source.Raw) }; }
    inline AVXF4 Minimum(const AVXF4& A, const AVXF4& B) { return { _mm_min_ps(A.Raw, B.Raw) }; }
    inline AVXF4 Maximum(const AVXF4& A, const AVXF4& B) { return { _mm_max_ps(A.Raw, B.Raw) }; }
    inline AVXF4 AbsoluteValue(const AVXF4& Source) { return { _mm_andnot_ps(_mm_set1_ps(-0.0f), Source.Raw) }; }
    inline AVXF4 Negate(const AVXF4& Source) { return { _mm_xor_ps(Source.Raw, _mm_set1_ps(-0.0f)) }; }
    inline AVXF4 Floor(const AVXF4& Source) { return { _mm_floor_ps(Source.Raw) }; }
    inline AVXF4 Ceiling(const AVXF4& Source) { return { _mm_ceil_ps(Source.Raw) }; }
    inline AVXF4 RoundNearest(const AVXF4& Source) {
        return { _mm_round_ps(Source.Raw, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC) };
    }
    inline AVXF4 Truncate(const AVXF4& Source) {
        return { _mm_round_ps(Source.Raw, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC) };
    }
    inline AVXF4 Clamp(const AVXF4& Source, const AVXF4& Min, const AVXF4& Max) {
        const AVXF4 Bounded = Maximum(Source, Min);
        return Minimum(Bounded, Max);
    }
    inline AVXF4 Lerp(const AVXF4& A, const AVXF4& B, const float Amount) {
        const AVXF4 Difference = B - A;
        return { _mm_fmadd_ps(Difference.Raw, _mm_set1_ps(Amount), A.Raw) };
    }

    //Float-256
    inline AVXF8 SquareRoot(const AVXF8& Source) { return { _mm256_sqrt_ps(Source.Raw) }; }
    inline AVXF8 Minimum(const AVXF8& A, const AVXF8& B) { return { _mm256_min_ps(A.Raw, B.Raw) }; }
    inline AVXF8 Maximum(const AVXF8& A, const AVXF8& B) { return { _mm256_max_ps(A.Raw, B.Raw) }; }
    inline AVXF8 AbsoluteValue(const AVXF8& Source) { return { _mm256_andnot_ps(_mm256_set1_ps(-0.0f), Source.Raw) }; }
    inline AVXF8 Negate(const AVXF8& Source) { return { _mm256_xor_ps(Source.Raw, _mm256_set1_ps(-0.0f)) }; }
    inline AVXF8 Floor(const AVXF8& Source) { return { _mm256_floor_ps(Source.Raw) }; }
    inline AVXF8 Ceiling(const AVXF8& Source) { return { _mm256_ceil_ps(Source.Raw) }; }
    inline AVXF8 RoundNearest(const AVXF8& Source) {
        return { _mm256_round_ps(Source.Raw, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC) };
    }
    inline AVXF8 Truncate(const AVXF8& Source) {
        return { _mm256_round_ps(Source.Raw, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC) };
    }
    inline AVXF8 Clamp(const AVXF8& Source, const AVXF8& Min, const AVXF8& Max) {
        const AVXF8 Bounded = Maximum(Source, Min);
        return Minimum(Bounded, Max);
    }
    inline AVXF8 Lerp(const AVXF8& A, const AVXF8& B, const float Amount) {
        const AVXF8 Difference = B - A;
        return { _mm256_fmadd_ps(Difference.Raw, _mm256_set1_ps(Amount), A.Raw) };
    }

    //Double
    inline AVXD4 SquareRoot(const AVXD4& Source) { return { _mm256_sqrt_pd(Source.Raw) }; }
    inline AVXD4 Minimum(const AVXD4& A, const AVXD4& B) { return { _mm256_min_pd(A.Raw, B.Raw) }; }
    inline AVXD4 Maximum(const AVXD4& A, const AVXD4& B) { return { _mm256_max_pd(A.Raw, B.Raw) }; }
    inline AVXD4 AbsoluteValue(const AVXD4& Source) { return { _mm256_andnot_pd(_mm256_set1_pd(-0.0), Source.Raw) }; }
    inline AVXD4 Negate(const AVXD4& Source) { return { _mm256_xor_pd(Source.Raw, _mm256_set1_pd(-0.0)) }; }
    inline AVXD4 Floor(const AVXD4& Source) { return { _mm256_floor_pd(Source.Raw) }; }
    inline AVXD4 Ceiling(const AVXD4& Source) { return { _mm256_ceil_pd(Source.Raw) }; }
    inline AVXD4 RoundNearest(const AVXD4& Source) {
        return { _mm256_round_pd(Source.Raw, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC) };
    }
    inline AVXD4 Truncate(const AVXD4& Source) {
        return { _mm256_round_pd(Source.Raw, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC) };
    }
    inline AVXD4 Clamp(const AVXD4& Source, const AVXD4& Min, const AVXD4& Max) {
        const AVXD4 Bounded = Maximum(Source, Min);
        return Minimum(Bounded, Max);
    }
    inline AVXD4 Lerp(const AVXD4& A, const AVXD4& B, const double Amount) {
        const AVXD4 Difference = B - A;
        return { _mm256_fmadd_pd(Difference.Raw, _mm256_set1_pd(Amount), A.Raw) };
    }

    //~~~~~~~ 4x64bit
    //64bit min / max / abs need AVX-512F + VL
    inline AVXI4 Minimum(const AVXI4&, const AVXI4&) = delete;
    inline AVXI4 UnsignedMinimum(const AVXI4&, const AVXI4&) = delete;
    inline AVXI4 Maximum(const AVXI4&, const AVXI4&) = delete;
    inline AVXI4 UnsignedMaximum(const AVXI4&, const AVXI4&) = delete;
    inline AVXI4 AbsoluteValue(const AVXI4&) = delete;
    //~~~~~~~ 8x32bit
    inline AVXI8 Minimum(const AVXI8& A, const AVXI8& B) { return { _mm256_min_epi32(A.Raw, B.Raw) }; }
    inline AVXI8 UnsignedMinimum(const AVXI8& A, const AVXI8& B) { return { _mm256_min_epu32(A.Raw, B.Raw) }; }
    inline AVXI8 Maximum(const AVXI8& A, const AVXI8& B) { return { _mm256_max_epi32(A.Raw, B.Raw) }; }
    inline AVXI8 UnsignedMaximum(const AVXI8& A, const AVXI8& B) { return { _mm256_max_epu32(A.Raw, B.Raw) }; }
    inline AVXI8 AbsoluteValue(const AVXI8& Source) { return { _mm256_abs_epi32(Source.Raw) }; }
    //~~~~~~~ 16x16bit
    inline AVXI16 Minimum(const AVXI16& A, const AVXI16& B) { return { _mm256_min_epi16(A.Raw, B.Raw) }; }
    inline AVXI16 UnsignedMinimum(const AVXI16& A, const AVXI16& B) { return { _mm256_min_epu16(A.Raw, B.Raw) }; }
    inline AVXI16 Maximum(const AVXI16& A, const AVXI16& B) { return { _mm256_max_epi16(A.Raw, B.Raw) }; }
    inline AVXI16 UnsignedMaximum(const AVXI16& A, const AVXI16& B) { return { _mm256_max_epu16(A.Raw, B.Raw) }; }
    inline AVXI16 AbsoluteValue(const AVXI16& Source) { return { _mm256_abs_epi16(Source.Raw) }; }
    //~~~~~~~ 32x8bit
    inline AVXI32 Minimum(const AVXI32& A, const AVXI32& B) { return { _mm256_min_epi8(A.Raw, B.Raw) }; }
    inline AVXI32 UnsignedMinimum(const AVXI32& A, const AVXI32& B) { return { _mm256_min_epu8(A.Raw, B.Raw) }; }
    inline AVXI32 Maximum(const AVXI32& A, const AVXI32& B) { return { _mm256_max_epi8(A.Raw, B.Raw) }; }
    inline AVXI32 UnsignedMaximum(const AVXI32& A, const AVXI32& B) { return { _mm256_max_epu8(A.Raw, B.Raw) }; }
    inline AVXI32 AbsoluteValue(const AVXI32& Source) { return { _mm256_abs_epi8(Source.Raw) }; }

    //~12-bit approximations
    inline AVXF3 ReciprocalFast(const AVXF3& Source) { return { _mm_rcp_ps(Source.Raw) }; }
    inline AVXF4 ReciprocalFast(const AVXF4& Source) { return { _mm_rcp_ps(Source.Raw) }; }
    inline AVXF8 ReciprocalFast(const AVXF8& Source) { return { _mm256_rcp_ps(Source.Raw) }; }
    inline AVXF3 ReciprocalSquareRootFast(const AVXF3& Source) { return { _mm_rsqrt_ps(Source.Raw) }; }
    inline AVXF4 ReciprocalSquareRootFast(const AVXF4& Source) { return { _mm_rsqrt_ps(Source.Raw) }; }
    inline AVXF8 ReciprocalSquareRootFast(const AVXF8& Source) { return { _mm256_rsqrt_ps(Source.Raw) }; }

    //Fused multiply-add
    inline AVXF3 MultiplyAdd(const AVXF3& A, const AVXF3& B, const AVXF3& C) {
        return { _mm_fmadd_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXF3 MultiplySubtract(const AVXF3& A, const AVXF3& B, const AVXF3& C) {
        return { _mm_fmsub_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXF4 MultiplyAdd(const AVXF4& A, const AVXF4& B, const AVXF4& C) {
        return { _mm_fmadd_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXF4 MultiplySubtract(const AVXF4& A, const AVXF4& B, const AVXF4& C) {
        return { _mm_fmsub_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXF8 MultiplyAdd(const AVXF8& A, const AVXF8& B, const AVXF8& C) {
        return { _mm256_fmadd_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXF8 MultiplySubtract(const AVXF8& A, const AVXF8& B, const AVXF8& C) {
        return { _mm256_fmsub_ps(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXD4 MultiplyAdd(const AVXD4& A, const AVXD4& B, const AVXD4& C) {
        return { _mm256_fmadd_pd(A.Raw, B.Raw, C.Raw) };
    }
    inline AVXD4 MultiplySubtract(const AVXD4& A, const AVXD4& B, const AVXD4& C) {
        return { _mm256_fmsub_pd(A.Raw, B.Raw, C.Raw) };
    }

    //Reductions
    inline float HorizontalSum(const AVXF3& Source) {
        __m128 Total = _mm_add_ss(Source.Raw, _mm_shuffle_ps(Source.Raw, Source.Raw, _MM_SHUFFLE(0, 0, 0, 1)));
        Total = _mm_add_ss(Total, _mm_movehl_ps(Source.Raw, Source.Raw));
        return _mm_cvtss_f32(Total);
    }
    inline float HorizontalSum(const AVXF4& Source) {
        __m128 Total = _mm_add_ps(Source.Raw, _mm_movehl_ps(Source.Raw, Source.Raw));
        Total = _mm_add_ss(Total, _mm_shuffle_ps(Total, Total, 1));
        return _mm_cvtss_f32(Total);
    }
    inline float HorizontalSum(const AVXF8& Source) {
        const __m128 Lower = _mm256_castps256_ps128(Source.Raw);
        const __m128 Upper = _mm256_extractf128_ps(Source.Raw, 1);
        __m128 Total = _mm_add_ps(Lower, Upper);
        Total = _mm_add_ps(Total, _mm_movehl_ps(Total, Total));
        Total = _mm_add_ss(Total, _mm_shuffle_ps(Total, Total, 1));
        return _mm_cvtss_f32(Total);
    }
    inline double HorizontalSum(const AVXD4& Source) {
        const __m128d Lower = _mm256_castpd256_pd128(Source.Raw);
        const __m128d Upper = _mm256_extractf128_pd(Source.Raw, 1);
        const __m128d Total = _mm_add_pd(Lower, Upper);
        return _mm_cvtsd_f64(_mm_add_sd(Total, _mm_unpackhi_pd(Total, Total)));
    }

    #pragma endregion

    //=====================================================================
    // GEOMETRY - register vectors
    //
    // The dot product is defined in any number of dimensions, so this
    // treats AVXF8 as one 8-component vector and AVXD4 as one 4-component
    // vector. The result is broadcast to every lane rather than returned
    // as a scalar, so it feeds straight back into register arithmetic
    // with no trip through a scalar register - which is what makes
    // Normalize below a pure register operation.
    //
    // Beware that DualDot will interleave the results. Every even
    // index member is the result of A0~B0, every odd is A1~B1.
    //=====================================================================
    #pragma region Register_Geometry
    inline AVXF3 DotProduct(const AVXF3& A, const AVXF3& B) {
        return { _mm_dp_ps(A.Raw, B.Raw, 0x7F) };
    }
    inline AVXF4 DotProduct(const AVXF4& A, const AVXF4& B) {
        return { _mm_dp_ps(A.Raw, B.Raw, 0xFF) };
    }
    inline AVXF8 DotProduct(const AVXF8& A, const AVXF8& B) {
        __m256 Temp = _mm256_mul_ps(A.Raw, B.Raw);
        Temp = _mm256_hadd_ps(Temp, Temp); //adjacent pairs
        Temp = _mm256_hadd_ps(Temp, Temp); //each half now holds its own 4-sum
        return { _mm256_add_ps(Temp, _mm256_permute2f128_ps(Temp, Temp, 0x01)) };
    }
    inline AVXD4 DotProduct(const AVXD4& A, const AVXD4& B) {
        __m256d Temp = _mm256_mul_pd(A.Raw, B.Raw);
        Temp = _mm256_hadd_pd(Temp, Temp);
        return { _mm256_add_pd(Temp, _mm256_permute2f128_pd(Temp, Temp, 0x01)) };
    }

    inline AVXF8 DualDot(const AVXF8& A0, const AVXF8& B0, const AVXF8& A1, const AVXF8& B1) {
        __m256 Temp = _mm256_hadd_ps(_mm256_mul_ps(A0.Raw, B0.Raw), _mm256_mul_ps(A1.Raw, B1.Raw));
        Temp = _mm256_hadd_ps(Temp, Temp);
        return { _mm256_add_ps(Temp, _mm256_permute2f128_ps(Temp, Temp, 0x01)) };
    }
    inline AVXD4 DualDot(const AVXD4& A0, const AVXD4& B0, const AVXD4& A1, const AVXD4& B1) {
        const __m256d Temp = _mm256_hadd_pd(_mm256_mul_pd(A0.Raw, B0.Raw), _mm256_mul_pd(A1.Raw, B1.Raw));
        return { _mm256_add_pd(Temp, _mm256_permute2f128_pd(Temp, Temp, 0x01)) };
    }

    inline AVXF3 CrossProduct(const AVXF3& A, const AVXF3& B) {
        const __m128 ShuffledA = _mm_shuffle_ps(A.Raw, A.Raw, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 ShuffledB = _mm_shuffle_ps(B.Raw, B.Raw, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 Right = _mm_mul_ps(B.Raw, ShuffledA);
        const __m128 Difference = _mm_fmsub_ps(A.Raw, ShuffledB, Right);
        return { _mm_shuffle_ps(Difference, Difference, _MM_SHUFFLE(3, 0, 2, 1)) };
    }
    //Localizes a vector to a reference frame
    inline AVXF3 Localize(const AVXF3& Vector, const AVXF3& Forward, const AVXF3& Up) {
        const AVXF3 Side = CrossProduct(Up, Forward);
        const AVXF3 AlongSide = _mm_dp_ps(Vector.Raw, Side.Raw, 0x71);
        const AVXF3 AlongUp = _mm_dp_ps(Vector.Raw, Up.Raw, 0x72);
        const AVXF3 AlongForward = _mm_dp_ps(Vector.Raw, Forward.Raw, 0x74);
        return AlongSide + AlongUp + AlongForward;
    }
    //Localizes a point to a reference frame
    inline AVXF3 Localize(const AVXF3& Point, const AVXF3& Origin, const AVXF3& Forward, const AVXF3& Up) {
        return Localize(Point - Origin, Forward, Up);
    }
    //Globalizes a vector out of a reference frame; the inverse of Localize
    inline AVXF3 Globalize(const AVXF3& Vector, const AVXF3& Forward, const AVXF3& Up) {
        const AVXF3 Side = CrossProduct(Up, Forward);

        //X, Y, and Z in every lane
        const __m128 AlongSide = _mm_shuffle_ps(Vector.Raw, Vector.Raw, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 AlongUp = _mm_shuffle_ps(Vector.Raw, Vector.Raw, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 AlongForward = _mm_shuffle_ps(Vector.Raw, Vector.Raw, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 Result = _mm_mul_ps(Side.Raw, AlongSide); //Side * x
        Result = _mm_fmadd_ps(Up.Raw, AlongUp, Result); //+ Up * y
        Result = _mm_fmadd_ps(Forward.Raw, AlongForward, Result); //+ Forward * z
        return { Result };
    }
    //Globalizes a point out of a reference frame; the inverse of Localize
    inline AVXF3 Globalize(const AVXF3& Point, const AVXF3& Origin, const AVXF3& Forward, const AVXF3& Up) {
        return Origin + Globalize(Point, Forward, Up);
    }
    inline AVXF3 LengthSquared(const AVXF3& Source) { return DotProduct(Source, Source); }
    inline AVXF4 LengthSquared(const AVXF4& Source) { return DotProduct(Source, Source); }
    inline AVXF8 LengthSquared(const AVXF8& Source) { return DotProduct(Source, Source); }
    inline AVXD4 LengthSquared(const AVXD4& Source) { return DotProduct(Source, Source); }

    inline AVXF3 Length(const AVXF3& Source) {
        const AVXF3 Squared = DotProduct(Source, Source);
        return SquareRoot(Squared);
    }
    inline AVXF4 Length(const AVXF4& Source) {
        const AVXF4 Squared = DotProduct(Source, Source);
        return SquareRoot(Squared);
    }
    inline AVXF8 Length(const AVXF8& Source) {
        const AVXF8 Squared = DotProduct(Source, Source);
        return SquareRoot(Squared);
    }
    inline AVXD4 Length(const AVXD4& Source) {
        const AVXD4 Squared = DotProduct(Source, Source);
        return SquareRoot(Squared);
    }

    inline AVXF3 Normalize(const AVXF3& Source) {
        const AVXF3 Magnitude = Length(Source);
        return Source / Magnitude;
    }
    inline AVXF4 Normalize(const AVXF4& Source) {
        const AVXF4 Magnitude = Length(Source);
        return Source / Magnitude;
    }
    inline AVXF8 Normalize(const AVXF8& Source) {
        const AVXF8 Magnitude = Length(Source);
        return Source / Magnitude;
    }
    inline AVXD4 Normalize(const AVXD4& Source) {
        const AVXD4 Magnitude = Length(Source);
        return Source / Magnitude;
    }

    inline AVXF3 SnapDirection(const AVXF3& Direction, const bool Snap45) {
        const AVXF3 TieBreak = LoadAVX(float3{ 1.0f, 1.00001f, 1.00002f });
        AVXF3 Weighted = Direction * TieBreak;
        AVXF3 Size = AbsoluteValue(Weighted);
        float Largest = std::max(std::max(Size.x(), Size.y()), Size.z());
        float Cut = Largest;
        if (Snap45) {
            float Middle = std::max(std::min(Size.x(), Size.y()), std::min(std::max(Size.x(), Size.y()), Size.z()));
            float EdgeScore = (Largest + Middle) * 0.70710678f;
            if (EdgeScore > Largest) {
                Cut = Middle;
            }
        }
        AVXF3 Kept = Clamp(Truncate(Weighted / Cut), LoadAVX(float3{ -1.0f, -1.0f, -1.0f }), LoadAVX(float3{ 1.0f, 1.0f, 1.0f }));
        return Normalize(Kept);
    }

    inline AVXF3 DistanceSquared(const AVXF3& A, const AVXF3& B) { return LengthSquared(A - B); }
    inline AVXF4 DistanceSquared(const AVXF4& A, const AVXF4& B) { return LengthSquared(A - B); }
    inline AVXF8 DistanceSquared(const AVXF8& A, const AVXF8& B) { return LengthSquared(A - B); }
    inline AVXD4 DistanceSquared(const AVXD4& A, const AVXD4& B) { return LengthSquared(A - B); }

    inline AVXF3 Distance(const AVXF3& A, const AVXF3& B) { return Length(A - B); }
    inline AVXF4 Distance(const AVXF4& A, const AVXF4& B) { return Length(A - B); }
    inline AVXF8 Distance(const AVXF8& A, const AVXF8& B) { return Length(A - B); }
    inline AVXD4 Distance(const AVXD4& A, const AVXD4& B) { return Length(A - B); }
    #pragma endregion
}