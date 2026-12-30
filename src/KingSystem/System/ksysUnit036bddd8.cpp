#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_unit036bddd8 {

constexpr u32 kFindPolyRootsAddr = 0x036be0f4u;
constexpr u32 kScaleMat33DoubleAddr = 0x036bec68u;
constexpr u32 kSortDoublesDescAddr = 0x036becd8u;
constexpr u32 kSolveEigenVectorAddr = 0x036bf068u;
constexpr u32 kStrtodAddr = 0x0420fb3cu;

constexpr u32 kDoubleZeroAddr = 0x10305858u;
constexpr u32 kDoubleOneAddr = 0x10305860u;
constexpr u32 kFloatOneAddr = 0x1030586cu;
constexpr u32 kFloatZeroAddr = 0x10305870u;
constexpr u32 kDoubleEpsAddr = 0x10305878u;
constexpr u32 kFloatEpsAddr = 0x10305880u;
constexpr u32 kPolyEpsScaleAddr = 0x10305938u;
constexpr u32 kEigenRangeMaxAddr = 0x10305940u;
constexpr u32 kEigenRangeMinAddr = 0x10305948u;
constexpr u32 kBrentThreeAddr = 0x10305958u;
constexpr u32 kDoubleNegOneAddr = 0x10305960u;
constexpr u32 kDoubleHalfAddr = 0x10305968u;
constexpr u32 kFloatHalfAddr = 0x10305970u;
constexpr u32 kFloatThreeAddr = 0x10305974u;
constexpr u32 kParseMaxDoubleAddr = 0x103059b8u;
constexpr u32 kPolyLeadCoeffAddr = 0x10305a38u;
constexpr u32 kHexBaseValAddr = 0x10495d24u;
constexpr u32 kHexBaseGuardAddr = 0x10495d28u;
constexpr u32 kOctBaseValAddr = 0x10495d2cu;
constexpr u32 kOctBaseGuardAddr = 0x10495d30u;
constexpr u32 kBinBaseValAddr = 0x10495d34u;
constexpr u32 kBinBaseGuardAddr = 0x10495d38u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kMachineEpsDoubleAddr = 0x10558df0u;

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fRaw, 0x0c);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline f64 readGuestF64(u32 addr) {
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
}

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline f64 readF64(const u8* ptr) {
    return static_cast<f64>(*reinterpret_cast<const botw::be<f64>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline void writeF64(u8* ptr, f64 val) { *reinterpret_cast<botw::be<f64>*>(ptr) = val; }

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

inline f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 three = readGuestF32(kFloatThreeAddr);
    const f32 half = readGuestF32(kFloatHalfAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * halfEst;
}

inline f64 evalPolyHorner(const f64* coeffs, s32 degree, f64 x) {
    f64 acc = coeffs[degree];
    for (s32 i = degree - 1; i >= 0; --i) {
        acc = std::fma(x, acc, coeffs[i]);
    }
    return acc;
}

inline f64 findRootBrent(const f64* coeffs, s32 degree, f64 x0, f64 x1, f64 machEps, f64 dZero,
                         f64 dOne) {
    f64 fa = evalPolyHorner(coeffs, degree, x0);
    if (std::fabs(fa) < machEps) {
        return x0;
    }
    f64 fb = evalPolyHorner(coeffs, degree, x1);
    if (std::fabs(fb) < machEps) {
        return x1;
    }

    const f64 dThree = readGuestF64(kBrentThreeAddr);
    const f64 dNegOne = readGuestF64(kDoubleNegOneAddr);
    const f64 dHalf = readGuestF64(kDoubleHalfAddr);
    const f64 twoEps = machEps + machEps;

    f64 a = x0;
    f64 b = x1;
    f64 c = a;
    f64 fc = fa;
    f64 d = b - a;
    f64 e = d;

    while (true) {
        if (std::fabs(fc) < std::fabs(fb)) {
            a = b;
            b = c;
            c = a;
            fa = fb;
            fb = fc;
            fc = fa;
        }

        const f64 m = dHalf * (c - b);
        const f64 tol = twoEps * std::fabs(b);
        if (std::fabs(m) <= tol || fb == dZero || a == b) {
            return b;
        }

        if (std::fabs(e) < tol || std::fabs(fa) <= std::fabs(fb)) {
            d = m;
            e = m;
        } else {
            const f64 s = fb / fa;
            f64 p = 0.0;
            f64 q = 0.0;
            if (a == c) {
                p = (m + m) * s;
                q = dOne - s;
            } else {
                const f64 r1 = fa / fc;
                const f64 r2 = fb / fc;
                const f64 r2m1 = r2 - dOne;
                p = s * std::fma((m + m) * r1, r1 - r2, -((b - a) * r2m1));
                q = (r1 - dOne) * r2m1 * (s - dOne);
            }
            if (p > dZero) {
                q = -q;
            } else {
                p = -p;
            }
            const f64 prevE = e;
            e = d;
            const f64 bound1 = std::fma(dThree * m, q, -std::fabs(tol * q));
            const f64 bound2 = std::fabs(dHalf * prevE * q);
            if ((p + p) < bound1 && p < bound2) {
                d = p / q;
            } else {
                d = m;
                e = m;
            }
        }

        a = b;
        fa = fb;
        if (std::fabs(d) > tol) {
            b = b + d;
        } else if (m > dZero) {
            b = b + tol;
        } else {
            b = b - tol;
        }

        fb = evalPolyHorner(coeffs, degree, b);
        const f64 signC = fc >= 0.0 ? dOne : dNegOne;
        if (fb * signC > dZero) {
            c = a;
            fc = fa;
            d = b - a;
            e = d;
        }
    }
}

} // namespace detail_unit036bddd8
#endif

namespace ksys {

s32 solveSymmetricEigen036bf2a0(u8* outVecsPtr, u8* outValsPtr, u8* matPtr) {
#if !BOTW_GUEST_LAYOUT
    (void)outVecsPtr;
    (void)outValsPtr;
    (void)matPtr;
    return 0;
#else
    using namespace detail_unit036bddd8;

    const f32 zeroX = readGuestF32(kZeroVec3Addr + 0x00u);
    const f32 zeroY = readGuestF32(kZeroVec3Addr + 0x04u);
    const f32 zeroZ = readGuestF32(kZeroVec3Addr + 0x08u);
    const f32 floatZero = readGuestF32(kFloatZeroAddr);
    for (u32 i = 0u; i < 3u; ++i) {
        writeF32(addOffset(outVecsPtr, i * 12u + 0x00u), zeroX);
        writeF32(addOffset(outVecsPtr, i * 12u + 0x04u), zeroY);
        writeF32(addOffset(outVecsPtr, i * 12u + 0x08u), zeroZ);
        writeF32(addOffset(outValsPtr, i * 4u), floatZero);
    }

    const f64 dZero = readGuestF64(kDoubleZeroAddr);
    f64 maxAbs = dZero;
    for (u32 r = 0u; r < 3u; ++r) {
        for (u32 c = 0u; c < 3u; ++c) {
            const f64 v = std::fabs(readF64(addOffset(matPtr, (r * 3u + c) * 8u)));
            if (maxAbs < v) {
                maxAbs = v;
            }
        }
    }

    const f64 epsD = readGuestF64(kDoubleEpsAddr);
    const f64 absMax = std::fabs(maxAbs);
    if (!(absMax > epsD)) {
        return 0;
    }
    const f64 dOne = readGuestF64(kDoubleOneAddr);
    const f64 clamped = absMax >= 0.0 ? absMax : dZero;
    const f64 refScale = (dOne - clamped) >= 0.0 ? dOne : clamped;
    if (!(absMax > epsD * refScale)) {
        return 0;
    }

    const f64 invMax = dOne / maxAbs;
    callGuest<void>(kScaleMat33DoubleAddr, matPtr, invMax);

    const f64 m00 = readF64(addOffset(matPtr, 0x00u));
    const f64 m01 = readF64(addOffset(matPtr, 0x08u));
    const f64 m02 = readF64(addOffset(matPtr, 0x10u));
    const f64 m10 = readF64(addOffset(matPtr, 0x18u));
    const f64 m11 = readF64(addOffset(matPtr, 0x20u));
    const f64 m12 = readF64(addOffset(matPtr, 0x28u));
    const f64 m20 = readF64(addOffset(matPtr, 0x30u));
    const f64 m21 = readF64(addOffset(matPtr, 0x38u));
    const f64 m22 = readF64(addOffset(matPtr, 0x40u));

    const f64 p1 = m02 * m21;
    const f64 p2 = m12 * m21;
    const f64 p3 = m00 * m12;
    const f64 p4 = m01 * m12;
    const f64 t1 = std::fma(m01, m10, p2);
    const f64 p5 = p4 * m20;
    const f64 p6 = m00 * m11;
    const f64 t2 = std::fma(m20, m02, t1);
    const f64 t3 = std::fma(p6, m22, p5);
    const f64 t4 = t2 - p6;
    const f64 t5 = std::fma(p1, m10, t3);
    const f64 p7 = m11 * m02;
    const f64 t6 = -std::fma(p3, m21, -t5);
    const f64 p8 = m22 * m01;
    const f64 t7 = -std::fma(p7, m20, -t6);
    const f64 t8 = -std::fma(m11, m22, -t4);
    const f64 c0Raw = -std::fma(p8, m10, -t7);
    const f64 c1Raw = -std::fma(m22, m00, -t8);
    const f64 c2Raw = (m00 + m11) + m22;

    std::array<f64, 4> poly = {
        -c0Raw,
        -c1Raw,
        -c2Raw,
        readGuestF64(kPolyLeadCoeffAddr),
    };

    const f64 machEps = readGuestF64(kMachineEpsDoubleAddr);
    f64 tol = readGuestF64(kPolyEpsScaleAddr) * machEps;
    f64 coeffSum = dZero;
    for (u32 i = 0u; i < 4u; ++i) {
        coeffSum += std::fabs(poly[i]);
    }

    botw::GuestLocal<std::array<botw::be<f64>, 3>> roots;
    s32 rootCount = 0;

    if (!(coeffSum > tol)) {
        rootCount = -1;
        callGuest<void>(kSortDoublesDescAddr, roots.ptr(), rootCount);
    } else {
        if (coeffSum > dOne) {
            tol *= coeffSum;
        }
        const f64 invSum = dOne / coeffSum;
        std::array<f64, 4> normPoly{};
        for (u32 i = 0u; i < 4u; ++i) {
            normPoly[i] = invSum * poly[i];
        }
        s32 degree = 3;
        while (std::fabs(normPoly[static_cast<std::size_t>(degree)]) < tol) {
            --degree;
        }
        if (degree == 0) {
            return 0;
        }

        const f64 rangeMax = readGuestF64(kEigenRangeMaxAddr);
        const f64 rangeMin = readGuestF64(kEigenRangeMinAddr);
        const f64 dHalf = readGuestF64(kDoubleHalfAddr);

        if (degree == 1) {
            const f64 root = -(normPoly[0] / normPoly[1]);
            (*roots)[0] = root;
            if (rangeMin < root - tol && root + tol < rangeMax) {
                rootCount = 1;
            } else {
                rootCount = 0;
            }
        } else {
            botw::GuestLocal<std::array<botw::be<f64>, 22>> derivCoeffs;
            for (s32 i = 1; i <= degree; ++i) {
                (*derivCoeffs)[static_cast<std::size_t>(i - 1)] =
                    static_cast<f64>(i) * normPoly[static_cast<std::size_t>(i)];
            }
            botw::GuestLocal<std::array<botw::be<f64>, 21>> derivRoots;
            const s32 numDerivRoots =
                callGuest<s32>(kFindPolyRootsAddr, derivRoots.ptr(), derivCoeffs.ptr(), degree - 1,
                               0, 0, rangeMin, rangeMax);
            if (numDerivRoots == -1) {
                return 0;
            }

            bool skipNext = false;
            f64 prevX = dZero;
            f64 prevVal = dZero;
            for (s32 i = 0; i <= numDerivRoots; ++i) {
                if (rootCount > degree) {
                    break;
                }
                if (i == 0) {
                    prevX = rangeMin;
                    prevVal = evalPolyHorner(normPoly.data(), degree, rangeMin);
                }
                const f64 curX = i == numDerivRoots
                                     ? rangeMax
                                     : static_cast<f64>((*derivRoots)[static_cast<std::size_t>(i)]);
                if (i == numDerivRoots) {
                    skipNext = false;
                }
                const f64 curVal = evalPolyHorner(normPoly.data(), degree, curX);

                if (skipNext) {
                    skipNext = false;
                } else if (std::fabs(curVal) < tol) {
                    if (i != numDerivRoots) {
                        (*roots)[static_cast<std::size_t>(rootCount)] = curX;
                        ++rootCount;
                        skipNext = true;
                    }
                } else if ((prevVal < dZero && curVal > dZero) ||
                           (prevVal > dZero && curVal < dZero)) {
                    const f64 root =
                        findRootBrent(normPoly.data(), degree, prevX, curX, machEps, dZero, dOne);
                    (*roots)[static_cast<std::size_t>(rootCount)] = root;
                    ++rootCount;
                    if (rootCount > 1) {
                        const f64 prevRoot =
                            static_cast<f64>((*roots)[static_cast<std::size_t>(rootCount - 2)]);
                        if (!(prevRoot < root - tol)) {
                            (*roots)[static_cast<std::size_t>(rootCount - 2)] =
                                (prevRoot + root) * dHalf;
                            --rootCount;
                        }
                    }
                }
                prevX = curX;
                prevVal = curVal;
            }
        }

        if (rootCount == 0) {
            return 0;
        }
        callGuest<void>(kSortDoublesDescAddr, roots.ptr(), rootCount);
    }

    s32 validCount = 0;
    if (rootCount != 0) {
        const f32 floatEps = readGuestF32(kFloatEpsAddr);
        const f32 floatOne = readGuestF32(kFloatOneAddr);
        u32 outVecIdx = 0u;
        u32 outValWriteIdx = 0u;
        u8* rootsBase = reinterpret_cast<u8*>(roots.ptr());
        u32 remaining = static_cast<u32>(rootCount);
        u32 i = 0u;
        do {
            botw::GuestLocal<std::array<botw::be<f64>, 9>> shiftedMat;
            for (u32 k = 0u; k < 9u; ++k) {
                (*shiftedMat)[k] = readF64(addOffset(matPtr, k * 8u));
            }
            const f64 lambda = readF64(addOffset(rootsBase, i * 8u));
            (*shiftedMat)[0] = static_cast<f64>((*shiftedMat)[0]) - lambda;
            (*shiftedMat)[4] = static_cast<f64>((*shiftedMat)[4]) - lambda;
            (*shiftedMat)[8] = static_cast<f64>((*shiftedMat)[8]) - lambda;

            botw::GuestLocal<Vec3fRaw> vec;
            vec->x = readGuestF32(kZeroVec3Addr + 0x00u);
            vec->y = readGuestF32(kZeroVec3Addr + 0x04u);
            vec->z = readGuestF32(kZeroVec3Addr + 0x08u);
            callGuest<void>(kSolveEigenVectorAddr, vec.ptr(), shiftedMat.ptr(), 10);

            const f32 vx = static_cast<f32>(vec->x);
            const f32 vy = static_cast<f32>(vec->y);
            const f32 vz = static_cast<f32>(vec->z);
            f32 len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (len > floatZero) {
                const f32 invLen = invSqrtNewton(len);
                vec->x = vx * invLen;
                vec->y = vy * invLen;
                vec->z = vz * invLen;
                len = len * invLen;
            }
            writeF32(addOffset(outValsPtr, outValWriteIdx * 4u), len);

            const f32 checkVal = readF32(addOffset(outValsPtr, i * 4u));
            const f32 absVal = std::fabs(checkVal);
            if (absVal > floatEps) {
                const f32 c1 = absVal >= 0.0f ? absVal : floatZero;
                const f32 c2 = (floatOne - c1) >= 0.0f ? floatOne : c1;
                if (absVal > floatEps * c2) {
                    writeF32(addOffset(outVecsPtr, outVecIdx * 12u + 0x00u),
                             static_cast<f32>(vec->x));
                    writeF32(addOffset(outVecsPtr, outVecIdx * 12u + 0x04u),
                             static_cast<f32>(vec->y));
                    writeF32(addOffset(outVecsPtr, outVecIdx * 12u + 0x08u),
                             static_cast<f32>(vec->z));
                    ++outValWriteIdx;
                    ++validCount;
                    ++outVecIdx;
                }
            }
            ++i;
        } while (--remaining != 0u);

        const u32 totalRoots = static_cast<u32>(rootCount);
        for (u32 k = 0u; k < totalRoots; ++k) {
            const f64 lambda = readF64(addOffset(rootsBase, k * 8u));
            writeF32(addOffset(outValsPtr, k * 4u), static_cast<f32>(lambda / invMax));
        }
    }

    return validCount;
#endif
}

u8* parseNumber036bd5b4(u8* outValPtr, u8* str, u8* outIsFloatPtr) {
#if !BOTW_GUEST_LAYOUT
    (void)outValPtr;
    (void)str;
    (void)outIsFloatPtr;
    return nullptr;
#else
    using namespace detail_unit036bddd8;

    u8 isFloat = 0u;
    bool allowFSuffix = false;
    bool isNeg = false;
    u32 acc = 0u;
    u8* endPtr = nullptr;

    u8 ch = readU8(str);
    if (ch == '+' || ch == '-') {
        if (ch == '-') {
            isNeg = true;
        }
        const u8 c1 = readU8(addOffset(str, 1u));
        if (static_cast<u8>(c1 - '0') >= 10u &&
            (c1 != '.' || static_cast<u8>(readU8(addOffset(str, 2u)) - '0') >= 10u)) {
            if (outIsFloatPtr != nullptr) {
                writeU8(outIsFloatPtr, isFloat);
            }
            if (isNeg) {
                writeF64(outValPtr, -readF64(outValPtr));
            }
            return endPtr;
        }
        str = addOffset(str, 1u);
        ch = readU8(str);
    } else if (ch == '.') {
        allowFSuffix = true;
        if (static_cast<u8>(readU8(addOffset(str, 1u)) - '0') >= 10u) {
            if (outIsFloatPtr != nullptr) {
                writeU8(outIsFloatPtr, isFloat);
            }
            return endPtr;
        }
        isFloat = 1u;
        str = addOffset(str, 1u);
        ch = readU8(str);
    }

    if (ch == '0' && readU8(addOffset(str, 1u)) != '.') {
        const u8 c1 = readU8(addOffset(str, 1u));
        if (c1 == 'x' || c1 == 'X') {
            if (readGuestU32(kHexBaseGuardAddr) == 0u) {
                writeGuestU32(kHexBaseGuardAddr, 1u);
                writeGuestU32(kHexBaseValAddr, 4u);
            }
            endPtr = addOffset(str, 2u);
            while (true) {
                const u8 d = readU8(endPtr);
                if (d >= '0' && d <= '9') {
                    acc = (acc << 4) + static_cast<u32>(d - '0');
                } else if (d >= 'A' && d <= 'F') {
                    acc = (acc << 4) + static_cast<u32>(d - '7');
                } else if (d >= 'a' && d <= 'f') {
                    acc = (acc << 4) + static_cast<u32>(d - 'W');
                } else {
                    break;
                }
                endPtr = addOffset(endPtr, 1u);
            }
            writeF64(outValPtr, static_cast<f64>(acc));
        } else if (c1 >= '0' && c1 <= '7') {
            if (readGuestU32(kOctBaseGuardAddr) == 0u) {
                writeGuestU32(kOctBaseGuardAddr, 1u);
                writeGuestU32(kOctBaseValAddr, 3u);
            }
            endPtr = addOffset(str, 1u);
            while (true) {
                const u8 d = readU8(endPtr);
                if (d < '0' || d > '7') {
                    break;
                }
                acc = (acc << 3) + static_cast<u32>(d - '0');
                endPtr = addOffset(endPtr, 1u);
            }
            writeF64(outValPtr, static_cast<f64>(acc));
        } else if (c1 == 'b' || c1 == 'B') {
            if (readGuestU32(kBinBaseGuardAddr) == 0u) {
                writeGuestU32(kBinBaseGuardAddr, 1u);
                writeGuestU32(kBinBaseValAddr, 1u);
            }
            endPtr = addOffset(str, 2u);
            while (true) {
                const u8 d = readU8(endPtr);
                if (d < '0' || d > '1') {
                    break;
                }
                acc = (acc << 1) + static_cast<u32>(d - '0');
                endPtr = addOffset(endPtr, 1u);
            }
            writeF64(outValPtr, static_cast<f64>(acc));
        } else {
            endPtr = addOffset(str, 1u);
            writeF64(outValPtr, static_cast<f64>(acc));
        }
    } else {
        u8* scan = str;
        bool sawDot = false;
        while (true) {
            const u8 d = readU8(scan);
            if (d == '.') {
                sawDot = true;
                break;
            }
            if (d >= '0' && d <= '9') {
                scan = addOffset(scan, 1u);
                continue;
            }
            if (d == 'E' || d == 'e') {
                const u8 e1 = readU8(addOffset(scan, 1u));
                if ((e1 == '+' || e1 == '-') &&
                    static_cast<u8>(readU8(addOffset(scan, 2u)) - '0') < 10u) {
                    isFloat = 1u;
                } else {
                    isFloat = 0u;
                }
            }
            break;
        }

        f64 val = 0.0;
        if (sawDot) {
            isFloat = 1u;
            allowFSuffix = true;
            botw::GuestLocal<botw::be<u32>> endOut;
            val = callGuest<f64>(kStrtodAddr, str, endOut.ptr());
            writeF64(outValPtr, val);
            endPtr = readPtr(reinterpret_cast<const u8*>(endOut.ptr()));
        } else if (isFloat != 0u) {
            botw::GuestLocal<botw::be<u32>> endOut;
            val = callGuest<f64>(kStrtodAddr, str, endOut.ptr());
            writeF64(outValPtr, val);
            endPtr = readPtr(reinterpret_cast<const u8*>(endOut.ptr()));
        } else {
            endPtr = str;
            while (true) {
                const u8 d = readU8(endPtr);
                if (d < '0' || d > '9') {
                    break;
                }
                acc = acc * 10u + static_cast<u32>(d - '0');
                endPtr = addOffset(endPtr, 1u);
            }
            val = static_cast<f64>(acc);
            writeF64(outValPtr, val);
        }

        if (std::fabs(val) <= readGuestF64(kParseMaxDoubleAddr)) {
            const u64 bits = std::bit_cast<u64>(val);
            const bool isNan =
                ((bits >> 52) & 0x7ffu) == 0x7ffu && (bits & 0x000fffffffffffffull) != 0ull;
            if (isNan) {
                endPtr = str;
            } else if (allowFSuffix) {
                const u8 tail = readU8(endPtr);
                if (tail == 'f' || tail == 'F') {
                    endPtr = addOffset(endPtr, 1u);
                }
            }
        }
    }

    if (outIsFloatPtr != nullptr) {
        writeU8(outIsFloatPtr, isFloat);
    }
    if (isNeg) {
        writeF64(outValPtr, -readF64(outValPtr));
    }
    return endPtr;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x036bf2a0, &ksys::solveSymmetricEigen036bf2a0);
BOTW_EXPORT(0x036bd5b4, &ksys::parseNumber036bd5b4);
