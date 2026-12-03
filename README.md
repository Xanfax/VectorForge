# VectorForge

[![License: GPL v3](https://img.shields.io/badge/License-GPL%20v3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![Version](https://img.shields.io/badge/version-0.4.0-green.svg)](#)
[![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](#)
[![ISA](https://img.shields.io/badge/ISA-AVX2%20%2B%20FMA3-orange.svg)](#)

Header-only AVX2 vector math library for C++. One header, no required dependencies.

```cpp
#include "VectorForge.hpp"

VFX::float8 Values;
Values <= 1.5f;                                  // splat

VFX::AVXF8 Registers = VFX::LoadAVX(Values);     // storage -> register
VFX::AVXF8 Doubled = Registers * 2.0f;
Values = VFX::StoreAVX(Doubled);                 // register -> storage

float First = Doubled.Lane<0>();                 // read one lane
```

> [!CAUTION]
> 0.4.0 breaks source compatibility with 0.3.3. Functions now return their results instead of writing to an out-parameter, and converting to DirectXMath now takes an explicit cast. See [Upgrading from 0.3.3](#upgrading-from-033).

---

## Requirements

| Compiler | Flags |
| :--- | :--- |
| MSVC | `/arch:AVX2 /std:c++20` |
| GCC / Clang | `-mavx2 -mfma -std=c++20` |

> [!IMPORTANT]
> The header hard-errors at compile time if AVX2 and FMA3 are not enabled. There is no runtime dispatch and no scalar fallback, so binaries built against it will not run on pre-Haswell hardware.

## Installation

Copy `VectorForge.hpp` into your include path. That's the whole install.

```cpp
#include "VectorForge.hpp"
using namespace VFX;   // optional
```

DirectXMath is optional. If it's on the include path, interop turns on automatically. See [DirectXMath interop](#directxmath-interop).

## Types

Everything lives in namespace `VFX`.

### Storage types

Plain memory, aligned where a register fills them.

| Float | Double | Integer |
| :--- | :--- | :--- |
| `float2` `float3` `float4` `float8` | `double2` `double3` `double4` | `int2` `int3` `int4` `int8` `int16` `int32` |

### Register types

One 128- or 256-bit register wrapped in a struct.

| Type | Register | Lanes | Pairs with |
| :--- | :--- | :--- | :--- |
| `AVXF3` | `__m128` | 3 × f32 | `float3` |
| `AVXF4` | `__m128` | 4 × f32 | `float4` |
| `AVXF8` | `__m256` | 8 × f32 | `float8` |
| `AVXD4` | `__m256d` | 4 × f64 | `double4` |
| `AVXI4` | `__m256i` | 4 × i64 | `int4` |
| `AVXI8` | `__m256i` | 8 × i32 | `int8` |
| `AVXI16` | `__m256i` | 16 × i16 | `int16` |
| `AVXI32` | `__m256i` | 32 × i8 | `int32` |

> [!NOTE]
> Integer types are named by **lane count**, not lane width. `AVXI8` is eight 32-bit lanes; `AVXI32` is thirty-two 8-bit lanes. A 256-bit integer register carries no lane width of its own, so the width lives in the type.

The underlying intrinsic is always reachable through `.Raw` for anything this header doesn't wrap.

### Moving between them

```cpp
AVXF3 Register = LoadAVX(Storage);        // storage -> register
float3 Storage = StoreAVX(Register);      // register -> storage

AVXF8 Wide = Combine(Lower, Upper);       // two AVXF4 -> one AVXF8
Split(Wide, Lower, Upper);                // one AVXF8 -> two AVXF4
```

`LoadAVX` also builds a wide register directly from narrow storage types: two `float4` or four `float2` into one `AVXF8`, or two `double2` into one `AVXD4`.

### Reading a single lane

Every register type can hand back one lane as a scalar.

| Type | Accessors | Returns |
| :--- | :--- | :--- |
| `AVXF3` | `x()` `y()` `z()` | `float` |
| `AVXF4` | `x()` `y()` `z()` `w()` | `float` |
| `AVXD4` | `x()` `y()` `z()` `w()` | `double` |
| `AVXI4` | `x()` `y()` `z()` `w()` | `int64_t` |
| `AVXF8` | `Lane<0..7>()` | `float` |
| `AVXI8` | `Lane<0..7>()` | `int32_t` |
| `AVXI16` | `Lane<0..15>()` | `int16_t` |
| `AVXI32` | `Lane<0..31>()` | `int8_t` |

Lane 0 is free: it is already sitting in the low bits of the register. Any other lane costs one shuffle or extract, plus one more to reach the upper half of a 256-bit register. `Lane<N>` indexes are checked at compile time, so an out-of-range lane is a build error rather than a bad read.

This is the usual way out of a broadcast result:

```cpp
float Distance = Length(A - B).x();
```

## API

<details>
<summary><b>Geometry</b></summary>

Available for both storage and register types.

`DotProduct` · `CrossProduct` · `Length` · `LengthSquared` · `Normalize` · `Distance` · `DistanceSquared` · `Lerp` · `Reflect`

`DualDot` computes two dot products in a single pass. Results interleave: even lanes hold `A0·B0`, odd lanes hold `A1·B1`.

Storage-type `DotProduct`, `Length`, `LengthSquared`, `Distance` and `DistanceSquared` return a scalar. The register-type versions broadcast their result to every lane instead, so it feeds straight back into register arithmetic without a trip through a scalar register. This is what keeps `Normalize` a pure register operation. When you do want the scalar, read lane 0 with `.x()`.

</details>

<details>
<summary><b>Per-lane maths</b></summary>

`SquareRoot` · `Minimum` · `Maximum` · `UnsignedMinimum` · `UnsignedMaximum` · `AbsoluteValue` · `Negate` · `Floor` · `Ceiling` · `RoundNearest` · `Truncate` · `Clamp` · `Lerp`

`AVXF3` and `AVXF4` also have unary minus (`-Vector`), which flips each lane's sign bit with one XOR.

</details>

<details>
<summary><b>Fused multiply-add</b></summary>

`MultiplyAdd` computes `A * B + C` in one instruction, with one rounding.

`MultiplySubtract` computes `A * B - C`.

</details>

<details>
<summary><b>Approximations and reductions</b></summary>

`ReciprocalFast` · `ReciprocalSquareRootFast`: roughly 12 bits of precision.

`HorizontalSum` collapses a register to a scalar. This is a reduction and costs accordingly, so keep it out of inner loops.

</details>

## Conventions

- **Results are returned.** Every function that produces a vector returns it.
  ```cpp
  AVXF3 Direction = Normalize(Source);
  ```
  The one exception is `Split`, which produces two registers and writes them to two out-parameters.

- **Nothing is comparable.** Every type deletes `==` `!=` `<` `>` `>=` `<=>`. None of them answer a yes/no question about a whole vector.

- **`<=` is the splat operator.** It fills every component with the given value. On register types it broadcasts to every lane.

- **Scalars are always the right operand.** The scalar overloads are members, so the vector has to be on the left. This is enforced by the language, not by convention.

- **Integer arithmetic wraps.** `+` `-` `*` on the integer storage types compute through the unsigned type of the same width, so overflow wraps exactly as it does in the `AVXI` registers. Nothing is undefined behaviour.

- **Operations with no hardware instruction are explicitly deleted**, not silently emulated. Calling one is a compile error naming the type:

  | Operation | Why |
  | :--- | :--- |
  | Integer register divide, any width | No such instruction exists in any generation |
  | `AVXI4` multiply | 64-bit lane multiply needs AVX-512DQ |
  | `AVXI32` multiply | 8-bit lane multiply does not exist |
  | `AVXI4` min / max / abs | Needs AVX-512F + VL |

> [!WARNING]
> `AVXF3` leaves the `w` lane **unspecified**, and has no `w()` accessor for that reason. `LoadAVX` fills it with zero and `DotProduct` masks it off, but the arithmetic operators do not, so garbage in `w` propagates through `+`, `-`, `*` and `/`. If you build an `AVXF3` from a raw `__m128`, zero `w` yourself or ignore it on read.

## DirectXMath interop

If `<DirectXMath.h>` is reachable on the include path, VectorForge includes it and defines `XMATH_IO`. There is nothing to configure: detection uses `__has_include` at compile time.

Conversion is deliberately one-sided. Moving **into** VectorForge is a plain assignment. Moving **out** to DirectXMath takes an explicit cast, so every place a value leaves the library is visible in the code.

| VectorForge | DirectXMath | Into VectorForge | Out to DirectXMath |
| :--- | :--- | :--- | :--- |
| `float2` | `XMFLOAT2` | implicit | `XMFLOAT2(Value)` |
| `float3` | `XMFLOAT3` | implicit | `XMFLOAT3(Value)` |
| `float4` | `XMFLOAT4` | implicit | `XMFLOAT4(Value)` |
| `AVXF3` | `XMVECTOR` | implicit | `static_cast<XMVECTOR>(Value)` or `.Raw` |
| `AVXF4` | `XMVECTOR` | implicit | `static_cast<XMVECTOR>(Value)` or `.Raw` |

```cpp
DirectX::XMFLOAT3 Position = { 1.f, 2.f, 3.f };
DirectX::XMVECTOR Rotation = {};

VFX::AVXF4 LocalRegister = Rotation;                        // XMVECTOR -> AVXF4
VFX::float3 LocalStorage = Position;                        // XMFLOAT3 -> float3

Position = DirectX::XMFLOAT3(LocalStorage);                 // float3 -> XMFLOAT3
Rotation = static_cast<DirectX::XMVECTOR>(LocalRegister);   // AVXF4 -> XMVECTOR
```

- **Conversion only.** No DirectXMath operators are added.
- **The `AVXF3`/`AVXF4` side doesn't depend on DirectXMath.** It converts from and to `__m128`, which `XMVECTOR` is on x64, so it works with or without the header.
- **Mixed arithmetic follows the left-operand rule.** `LocalStorage + Position` compiles, because `Position` converts to `float3`. `Position + LocalStorage` does not, because conversions are never applied to the left-hand object of a member operator, and `float3` never converts back to `XMFLOAT3` on its own.

> [!NOTE]
> Detection checks that the header *exists*, not that you want it. Every translation unit that includes VectorForge on a machine with the Windows SDK pays the cost of parsing DirectXMath.

## Upgrading from 0.3.3

Most code needs two mechanical edits:

1. **Turn each out-parameter call into an assignment** from the return value. `Lerp` and `Clamp` also lose the `Destination` argument from the middle of their parameter lists.
   ```cpp
   // 0.3.3
   AVXF3 Position; LoadAVX(Stored, Position);
   Lerp(A, B, Result, Amount);

   // 0.4.0
   AVXF3 Position = LoadAVX(Stored);
   Result = Lerp(A, B, Amount);
   ```
2. **Add an explicit cast** wherever a VectorForge value is handed to DirectXMath, as shown in [DirectXMath interop](#directxmath-interop).

Code that only passes DirectXMath values *into* VectorForge needs no changes. The `VECTOR_IO` macro has been removed.

## License

GPL-3.0-only. See [the header](VectorForge.hpp) for the full notice.

The copyright holder reserves the right to license VectorForge under separate commercial terms. No commercial license is granted except by written agreement.

Copyright © 2026 StellarWorks/Xada Engine
