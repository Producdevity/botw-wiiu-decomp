#include <array>
#include <bit>
#include <cmath>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0385905c {

constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kSafeStringCheckFnAddr = 0x1026392cu;
constexpr u32 kTermCharAddr = 0x10263a00u;

constexpr u32 kWorldMgrGlobalAddr = 0x1046cd00u;
constexpr u32 kMapMgrGlobalAddr = 0x1047c318u;
constexpr u32 kGameSceneGlobalAddr = 0x1046d3acu;
constexpr u32 kLodFlagsGlobalAddr = 0x10580d38u;

constexpr u32 kDefaultScaleConstAddr = 0x10327af0u;
constexpr u32 kZeroConstAddr = 0x10327af4u;
constexpr u32 kHalfConstAddr = 0x10327af8u;
constexpr u32 kThreeConstAddr = 0x10327afcu;
constexpr u32 kExtraDistAddConstAddr = 0x10327b00u;
constexpr u32 kNearThreshScaleConstAddr = 0x10327b28u;
constexpr u32 kOcclusionDistSqConstAddr = 0x10327b2cu;
constexpr u32 kLodDistPadBConstAddr = 0x10327b38u;
constexpr u32 kLodDistPadAConstAddr = 0x10327b3cu;
constexpr u32 kMaxCullDistSqConstAddr = 0x10327b40u;
constexpr u32 kMidDistSqConstAddr = 0x10327b44u;
constexpr u32 kStepDistAddConstAddr = 0x10327b48u;
constexpr u32 kBackCullOffsetConstAddr = 0x10327b4cu;
constexpr u32 kBucketDistSqConstAddr = 0x10327b50u;

constexpr u32 kFilterSubstrAAddr = 0x10327b5cu;
constexpr u32 kFilterSubstrBAddr = 0x10327b54u;

constexpr u32 kScalePrefixAAddr = 0x10327ec4u;
constexpr u32 kScaleProfileBAddr = 0x10327eccu;
constexpr u32 kScaleTagAddr = 0x10327ed4u;
constexpr u32 kScaleNamePrefixAddr = 0x10327edcu;
constexpr u32 kScaleProfileAAddr = 0x10327ee8u;
constexpr u32 kScaleNameSubstrAddr = 0x10327ef4u;
constexpr u32 kScaleProfileCAddr = 0x10327f00u;

constexpr u32 kDistOverride1AAddr = 0x10327f0cu;
constexpr u32 kDistOverride1BAddr = 0x10327f10u;
constexpr u32 kDistOverride2AAddr = 0x10327f14u;
constexpr u32 kDistOverride2BAddr = 0x10327f18u;
constexpr u32 kDistOverride3BAddr = 0x10327f1cu;
constexpr u32 kDistOverride4AAddr = 0x10327f20u;
constexpr u32 kDistOverride4BAddr = 0x10327f24u;
constexpr u32 kDistPrefix3Addr = 0x10327f28u;
constexpr u32 kDistPrefix1AAddr = 0x10327f30u;
constexpr u32 kDistPrefix1BAddr = 0x10327f3cu;
constexpr u32 kDistName2Addr = 0x10327f4cu;
constexpr u32 kDistProfile4Addr = 0x10327f60u;

struct Vec3fGuest {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct SafeStringGuest {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* ptr) { return *ptr; }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline s8 readGuestS8(const u8* ptr) { return static_cast<s8>(*ptr); }

inline u16 readGuestU16(const u8* ptr) {
    return reinterpret_cast<const botw::be<u16>*>(ptr)->get();
}

inline u32 readGuestU32(const u8* ptr) {
    return reinterpret_cast<const botw::be<u32>*>(ptr)->get();
}

inline u32 readGuestU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void writeGuestU32(u8* ptr, u32 val) { reinterpret_cast<botw::be<u32>*>(ptr)->set(val); }

inline s32 readGuestS32(const u8* ptr) {
    return reinterpret_cast<const botw::be<s32>*>(ptr)->get();
}

inline void writeGuestS32(u8* ptr, s32 val) { reinterpret_cast<botw::be<s32>*>(ptr)->set(val); }

inline f32 readGuestF32(const u8* ptr) {
    return reinterpret_cast<const botw::be<f32>*>(ptr)->get();
}

inline f32 readGuestF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline void writeGuestF32(u8* ptr, f32 val) { reinterpret_cast<botw::be<f32>*>(ptr)->set(val); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readGuestU32(ptr)); }

inline u8* readGuestPtr(u32 addr) { return botw::guest_to_host<u8>(readGuestU32(addr)); }

inline void writeGuestPtr(u8* ptr, const void* val) {
    writeGuestU32(ptr, botw::host_to_guest(val));
}

inline f32 addF32(f32 a, f32 b) {
    const volatile f32 va = a;
    return va + b;
}

inline f32 invSqrtF32(f32 x, f32 halfConst, f32 threeConst) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 refine = -std::fma(estSq, x, -threeConst);
    return refine * halfEst;
}

inline bool isSphereInFrustum(const u8* frustumBase, f32 px, f32 py, f32 pz, f32 radius) {
    const f32 vz = std::fma(readGuestF32(addGuestOffset(frustumBase, 40u)), pz,
                            std::fma(readGuestF32(addGuestOffset(frustumBase, 32u)), px,
                                     readGuestF32(addGuestOffset(frustumBase, 36u)) * py)) +
                   readGuestF32(addGuestOffset(frustumBase, 44u));
    const f32 negVz = -vz;
    if (negVz < (readGuestF32(addGuestOffset(frustumBase, 224u)) - radius))
        return false;
    if (readGuestF32(addGuestOffset(frustumBase, 228u)) < (negVz - radius))
        return false;

    const f32 vx = std::fma(readGuestF32(addGuestOffset(frustumBase, 8u)), pz,
                            std::fma(readGuestF32(addGuestOffset(frustumBase, 0u)), px,
                                     readGuestF32(addGuestOffset(frustumBase, 4u)) * py)) +
                   readGuestF32(addGuestOffset(frustumBase, 12u));
    const f32 vy = std::fma(readGuestF32(addGuestOffset(frustumBase, 24u)), pz,
                            std::fma(readGuestF32(addGuestOffset(frustumBase, 16u)), px,
                                     readGuestF32(addGuestOffset(frustumBase, 20u)) * py)) +
                   readGuestF32(addGuestOffset(frustumBase, 28u));

    for (u32 i = 0; i < 4u; ++i) {
        const u32 nOff = 260u + i * 12u;
        const f32 nx = readGuestF32(addGuestOffset(frustumBase, nOff));
        const f32 ny = readGuestF32(addGuestOffset(frustumBase, nOff + 4u));
        const f32 nz = readGuestF32(addGuestOffset(frustumBase, nOff + 8u));
        const f32 planeD = readGuestF32(addGuestOffset(frustumBase, 308u + i * 4u));
        const f32 xyDot = addF32(vx * nx, vy * ny);
        const f32 dist = std::fma(vz, nz, xyDot) - planeD;
        if (!(dist < radius))
            return false;
    }
    return true;
}

inline bool startsWithGuestStr(const u8* str, u32 prefixAddr, u8 termChar) {
    const u8* prefix = botw::guest_to_host<const u8>(prefixAddr);
    u32 idx = 0u;
    u8 ch = *prefix;
    while (ch != termChar) {
        if (*addGuestOffset(str, idx) != ch)
            return false;
        ++idx;
        ch = *addGuestOffset(prefix, idx);
    }
    return true;
}

inline bool safeStringEquals(u8* lhsSafeStr, u32 rhsCstrAddr, u8 termChar) {
    botw::GuestLocal<SafeStringGuest> rhs;
    rhs.ptr()->cstr.set(rhsCstrAddr);
    rhs.ptr()->vtable.set(kSafeStringVtable);

    u8* vt1 = readGuestPtr(addGuestOffset(lhsSafeStr, 4u));
    botw::abi::call<void>(readGuestU32(addGuestOffset(vt1, 0x1cu)), lhsSafeStr);
    u8* vt2 = readGuestPtr(addGuestOffset(lhsSafeStr, 4u));
    botw::abi::call<void>(readGuestU32(addGuestOffset(vt2, 0x1cu)), lhsSafeStr);

    const u32 lhsAddr = readGuestU32(lhsSafeStr);
    u8* rhsVt = botw::guest_to_host<u8>(rhs.ptr()->vtable.get());
    botw::abi::call<void>(readGuestU32(addGuestOffset(rhsVt, 0x1cu)), rhs.ptr());

    const u32 rhsAddr = rhs.ptr()->cstr.get();
    if (lhsAddr == rhsAddr)
        return true;

    const u8* lhsPtr = botw::guest_to_host<const u8>(readGuestU32(lhsSafeStr));
    const u8* rhsPtr = botw::guest_to_host<const u8>(rhsAddr);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = *addGuestOffset(lhsPtr, i);
        const u8 c2 = *addGuestOffset(rhsPtr, i);
        if (c1 != c2)
            return false;
        if (c1 == termChar)
            return true;
    }
    return false;
}

inline s32 calcSafeStringLength(const u8* str, u8 termChar) {
    s32 len = 0;
    while (*addGuestOffset(str, static_cast<u32>(len)) != termChar) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

inline bool safeStringContains(u8* lhsSafeStr, u32 needleCstrAddr, u8 termChar) {
    botw::GuestLocal<SafeStringGuest> needle;
    needle.ptr()->cstr.set(needleCstrAddr);
    needle.ptr()->vtable.set(kSafeStringVtable);

    u8* lhsVt = readGuestPtr(addGuestOffset(lhsSafeStr, 4u));
    botw::abi::call<void>(readGuestU32(addGuestOffset(lhsVt, 0x1cu)), lhsSafeStr);
    const s32 hayLen = calcSafeStringLength(readGuestPtr(lhsSafeStr), termChar);

    u8* needleVt = botw::guest_to_host<u8>(needle.ptr()->vtable.get());
    botw::abi::call<void>(readGuestU32(addGuestOffset(needleVt, 0x1cu)), needle.ptr());
    const u32 checkFn = readGuestU32(kSafeStringCheckFnAddr);
    const s32 needleLen =
        calcSafeStringLength(botw::guest_to_host<const u8>(needle.ptr()->cstr.get()), termChar);

    const s32 maxOff = hayLen - needleLen;
    if (maxOff < 0)
        return false;

    botw::GuestLocal<SafeStringGuest> sub;
    for (s32 off = 0; off <= maxOff; ++off) {
        sub.ptr()->cstr.set(readGuestU32(lhsSafeStr) + static_cast<u32>(off));
        sub.ptr()->vtable.set(kSafeStringVtable);
        botw::abi::call<void>(checkFn, sub.ptr());
        u8* subVt = botw::guest_to_host<u8>(sub.ptr()->vtable.get());
        botw::abi::call<void>(readGuestU32(addGuestOffset(subVt, 0x1cu)), sub.ptr());
        const u32 subAddr = sub.ptr()->cstr.get();

        u8* needleVt2 = botw::guest_to_host<u8>(needle.ptr()->vtable.get());
        botw::abi::call<void>(readGuestU32(addGuestOffset(needleVt2, 0x1cu)), needle.ptr());
        const u32 needleAddr = needle.ptr()->cstr.get();

        bool match = false;
        if (subAddr == needleAddr || needleLen <= 0) {
            match = true;
        } else {
            const u8* sPtr = botw::guest_to_host<const u8>(sub.ptr()->cstr.get());
            const u8* nPtr = botw::guest_to_host<const u8>(needleAddr);
            s32 rem = needleLen;
            u32 idx = 0u;
            if (*sPtr == *nPtr) {
                while (true) {
                    const u8 c = *addGuestOffset(sPtr, idx);
                    --rem;
                    if (c == termChar || rem == 0) {
                        match = true;
                        break;
                    }
                    ++idx;
                    if (*addGuestOffset(sPtr, idx) != *addGuestOffset(nPtr, idx))
                        break;
                }
            }
        }
        if (match)
            return true;
    }
    return false;
}

} // namespace detail_0385905c
#endif

bool evaluateActorLodLevel(u8* self, u8* lodEntry, const u8* pos, f32 radius, f32 distSq) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0385905c;

    const f32 px = readGuestF32(pos);
    const f32 py = readGuestF32(addGuestOffset(pos, 4u));
    const f32 pz = readGuestF32(addGuestOffset(pos, 8u));

    const bool inFrustum1 = isSphereInFrustum(addGuestOffset(self, 3684u), px, py, pz, radius);
    u32 flagsLo = readGuestU32(addGuestOffset(lodEntry, 0x0cu));
    if (inFrustum1)
        flagsLo |= 0x20000000u;
    else
        flagsLo &= ~0x20000000u;
    flagsLo &= ~0x00200000u;
    writeGuestU32(addGuestOffset(lodEntry, 0x0cu), flagsLo);

    const f32 thresh = std::fma(readGuestF32(kNearThreshScaleConstAddr),
                                readGuestF32(addGuestOffset(lodEntry, 0x5cu)), radius);
    u8* actor = readGuestPtr(addGuestOffset(lodEntry, 0x2cu));
    u8* mapObj = readGuestPtr(addGuestOffset(actor, 0x4fcu));

    if (distSq < thresh * thresh) {
        writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 0u);
    } else if ((flagsLo & 0x20000000u) != 0u) {
        const f32 rad2 = readGuestF32(addGuestOffset(lodEntry, 0x48u));
        const f32 doubleRad = rad2 + rad2;
        const f32 doubleRadSq = doubleRad * doubleRad;
        bool setLevel3 = false;
        if (mapObj != nullptr) {
            if (((readGuestU16(addGuestOffset(lodEntry, 0x26u)) >> 4) & 1u) != 0u) {
                f32 invDist = readGuestF32(kZeroConstAddr);
                if (distSq > invDist) {
                    invDist = invSqrtF32(distSq, readGuestF32(kHalfConstAddr),
                                         readGuestF32(kThreeConstAddr));
                }
                const f32 dist = invDist * distSq;
                const f32 metric = readGuestF32(addGuestOffset(self, 0xf58u)) * dist;
                if (!(metric < readGuestF32(addGuestOffset(lodEntry, 0x6cu))))
                    setLevel3 = true;
            } else if (distSq > doubleRadSq) {
                setLevel3 = true;
            }
        }

        if (setLevel3) {
            writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 3u);
        } else {
            bool canOcclude = false;
            if (isSphereInFrustum(addGuestOffset(self, 4252u), px, py, pz, radius) &&
                ((readGuestU32(kLodFlagsGlobalAddr) >> 8) & 1u) != 0u &&
                ((readGuestU32(addGuestOffset(lodEntry, 0x14u)) >> 25) & 1u) != 0u &&
                readGuestPtr(addGuestOffset(lodEntry, 0x30u)) != nullptr &&
                readGuestPtr(addGuestOffset(actor, 0x330u)) != nullptr) {
                u8* actorVt = readGuestPtr(addGuestOffset(actor, 0xe8u));
                if (botw::abi::call<s32>(readGuestU32(addGuestOffset(actorVt, 0x13cu)), actor) ==
                    0) {
                    u8* actor2 = readGuestPtr(addGuestOffset(lodEntry, 0x2cu));
                    if (readGuestPtr(addGuestOffset(actor2, 0x1f4u)) != nullptr ||
                        readGuestPtr(addGuestOffset(actor2, 0x1f0u)) != nullptr ||
                        distSq > readGuestF32(kOcclusionDistSqConstAddr)) {
                        canOcclude = true;
                    }
                }
            }

            if (!canOcclude) {
                writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 1u);
            } else {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x00200000u);
                if (botw::abi::call<s32>(0x03852e2cu, lodEntry) == 0) {
                    const s32 occluded = botw::abi::call<s32>(0x03852e50u, lodEntry);
                    const u32 curLo = readGuestU32(addGuestOffset(lodEntry, 0x0cu));
                    if (occluded != 0) {
                        writeGuestU32(addGuestOffset(lodEntry, 0x0cu), curLo | 0x10000000u);
                        writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 4u);
                    } else {
                        writeGuestU32(addGuestOffset(lodEntry, 0x0cu), curLo & ~0x10000000u);
                        writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 1u);
                    }
                }
            }
        }
    } else {
        if (mapObj != nullptr) {
            const f32 rad2 = readGuestF32(addGuestOffset(lodEntry, 0x48u));
            if (distSq > rad2 * rad2)
                writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 5u);
            else
                writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 2u);
        } else {
            writeGuestU32(addGuestOffset(lodEntry, 0x1cu), 2u);
        }
    }

    return (readGuestU32(addGuestOffset(lodEntry, 0x0cu)) & 0x20000000u) != 0u;
#else
    (void)self;
    (void)lodEntry;
    (void)pos;
    (void)radius;
    (void)distSq;
    return false;
#endif
}

void updateLodEntries(u8* self, const u8* camPos) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0385905c;

    u8* levelCounts = addGuestOffset(self, 0x12ecu);
    botw::abi::call<void>(kOSBlockSetAddr, levelCounts, 0, 0x18u);

    writeGuestU32(addGuestOffset(self, 0x134cu), 0u);
    writeGuestU32(addGuestOffset(self, 0x1370u), 0u);
    writeGuestU32(addGuestOffset(self, 0x1358u), 0u);
    writeGuestU32(addGuestOffset(self, 0x1350u), 0u);
    writeGuestU32(addGuestOffset(self, 0x1360u), 0u);
    writeGuestU32(addGuestOffset(self, 0x1354u), 0u);
    writeGuestU32(addGuestOffset(self, 0x136cu), 0u);
    writeGuestU32(addGuestOffset(self, 0x1368u), 0u);
    writeGuestU32(addGuestOffset(self, 0x135cu), 0u);
    writeGuestU32(addGuestOffset(self, 0x1384u), 0u);

    const f32 bucketDistSq = readGuestF32(kBucketDistSqConstAddr);
    const f32 midDistSq = readGuestF32(kMidDistSqConstAddr);
    const f32 maxCullDistSq = readGuestF32(kMaxCullDistSqConstAddr);
    const f32 padA = readGuestF32(kLodDistPadAConstAddr);
    const f32 padB = readGuestF32(kLodDistPadBConstAddr);
    const f32 extraDistAdd = readGuestF32(kExtraDistAddConstAddr);
    const f32 zeroConst = readGuestF32(kZeroConstAddr);
    const f32 backCullOffset = readGuestF32(kBackCullOffsetConstAddr);
    const u8 termChar = readGuestU8(kTermCharAddr);
    const s32 sceneFlag =
        readGuestS32(addGuestOffset(readGuestPtr(kGameSceneGlobalAddr), 0x175b0u));

    if (readGuestS32(addGuestOffset(self, 0x814u)) <= 0)
        return;

    botw::GuestLocal<Vec3fGuest> actorPos;
    botw::GuestLocal<botw::be<f32>> radiusLocal;
    botw::GuestLocal<botw::be<f32>> distSqLocal;

    u32 idx = 0u;
    do {
        u8* lodEntry = (idx < 0x200u) ? readGuestPtr(addGuestOffset(self, 0x14u + idx * 4u))
                                      : readGuestPtr(addGuestOffset(self, 0x14u));
        u8* actor = readGuestPtr(addGuestOffset(lodEntry, 0x2cu));

        botw::abi::call<void>(0x03855850u, actorPos.ptr(), radiusLocal.ptr(), distSqLocal.ptr(),
                              actor, camPos);
        const f32 scaledRadius =
            radiusLocal.ptr()->get() * readGuestF32(addGuestOffset(lodEntry, 0x44u));
        radiusLocal.ptr()->set(scaledRadius);
        const f32 distSq = distSqLocal.ptr()->get();

        bool forceSkip = false;
        if (((readGuestU32(kLodFlagsGlobalAddr) >> 3) & 1u) != 0u) {
            forceSkip = true;
        } else if (((readGuestU32(kLodFlagsGlobalAddr) >> 10) & 1u) != 0u) {
            u8* profileStr1 = botw::abi::call<u8*>(0x03798bf0u, actor);
            bool matchesFilter = safeStringContains(profileStr1, kFilterSubstrAAddr, termChar);
            if (!matchesFilter) {
                u8* profileStr2 = botw::abi::call<u8*>(0x03798bf0u, actor);
                matchesFilter = safeStringContains(profileStr2, kFilterSubstrBAddr, termChar);
            }
            if (matchesFilter) {
                botw::abi::call<void>(0x0384ca20u, lodEntry);
                const u32 lvlOff =
                    static_cast<u32>(readGuestS32(addGuestOffset(lodEntry, 0x1cu)) * 4);
                writeGuestS32(addGuestOffset(levelCounts, lvlOff),
                              readGuestS32(addGuestOffset(levelCounts, lvlOff)) + 1);
                botw::abi::call<void>(0x038540c0u, self, lodEntry);
                ++idx;
                continue;
            }
            forceSkip = true;
        }

        if (forceSkip) {
            if (((readGuestU32(addGuestOffset(lodEntry, 0x14u)) >> 6) & 1u) != 0u) {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x40u);
            }
            const u32 lvlOff = static_cast<u32>(readGuestS32(addGuestOffset(lodEntry, 0x1cu)) * 4);
            writeGuestS32(addGuestOffset(levelCounts, lvlOff),
                          readGuestS32(addGuestOffset(levelCounts, lvlOff)) + 1);
            botw::abi::call<void>(0x038540c0u, self, lodEntry);
            ++idx;
            continue;
        }

        const s32 inFrustum =
            botw::abi::call<s32>(0x038552e0u, self, lodEntry, actorPos.ptr(), scaledRadius, distSq);
        botw::abi::call<void>(0x03855a50u, self, lodEntry, actorPos.ptr(), distSq);

        const u32 flagsLo = readGuestU32(addGuestOffset(lodEntry, 0x0cu));
        if ((flagsLo & 0x40u) == 0u)
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu), flagsLo & ~0x80u);
        else
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu), flagsLo | 0x80u);

        if (botw::abi::call<s32>(0x03797790u, actor, 0x39u) != 0) {
            const s32 lvl = readGuestS32(addGuestOffset(lodEntry, 0x1cu));
            if ((lvl == 2 || lvl == 5) &&
                zeroConst < readGuestF32(addGuestOffset(lodEntry, 0x28u))) {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) & ~0x40u);
            }
        }

        const s8 bucketIdx = readGuestS8(addGuestOffset(lodEntry, 0x24u));
        if (bucketIdx >= 0) {
            u8* bucket = addGuestOffset(self, 0x13dcu + static_cast<u32>(bucketIdx) * 0x210u);
            const bool hasExtra = readGuestPtr(addGuestOffset(actor, 0x1f4u)) != nullptr ||
                                  readGuestPtr(addGuestOffset(actor, 0x1f0u)) != nullptr;
            const bool nearBucket =
                ((readGuestU32(addGuestOffset(lodEntry, 0x14u)) >> 26) & 1u) != 0u ||
                !(bucketDistSq <= distSq);
            const bool isLvl3Flag =
                readGuestS32(addGuestOffset(lodEntry, 0x1cu)) == 3 &&
                ((readGuestU16(addGuestOffset(lodEntry, 0x26u)) >> 5) & 1u) != 0u;

            if ((readGuestU32(addGuestOffset(lodEntry, 0x0cu)) & 0x40u) == 0u ||
                (!hasExtra && !nearBucket && !isLvl3Flag)) {
                writeGuestS32(bucket, readGuestS32(bucket) + 1);
            } else if (readGuestS32(addGuestOffset(lodEntry, 0x1cu)) == 2 || hasExtra ||
                       isLvl3Flag) {
                const s32 cnt = readGuestS32(addGuestOffset(bucket, 0x208u));
                if (cnt < 0x40) {
                    u8* arr = addGuestOffset(bucket, 8u);
                    if (static_cast<u32>(cnt) < 0x40u)
                        writeGuestPtr(addGuestOffset(arr, static_cast<u32>(cnt * 8)), lodEntry);
                    else
                        writeGuestPtr(arr, lodEntry);
                    const u32 cnt2 = readGuestU32(addGuestOffset(bucket, 0x208u));
                    u8* distSlot = (cnt2 < 0x40u) ? addGuestOffset(arr, cnt2 * 8u + 4u)
                                                  : addGuestOffset(arr, 4u);
                    writeGuestF32(distSlot, distSq);
                    writeGuestS32(addGuestOffset(bucket, 0x208u), static_cast<s32>(cnt2) + 1);
                }
            }
        }

        if (((readGuestU32(kLodFlagsGlobalAddr) >> 11) & 1u) != 1u &&
            ((readGuestU32(addGuestOffset(lodEntry, 0x14u)) >> 8) & 1u) != 0u &&
            ((readGuestU32(addGuestOffset(actor, 0x364u)) >> 9) & 1u) == 0u && sceneFlag == 0 &&
            readGuestS32(addGuestOffset(lodEntry, 0x1cu)) != 0 &&
            !(readGuestF32(addGuestOffset(readGuestPtr(addGuestOffset(lodEntry, 0x2cu)), 0x494u)) >
              zeroConst)) {
            const f32 dx = actorPos.ptr()->x.get() - readGuestF32(camPos);
            const f32 dy = actorPos.ptr()->y.get() - readGuestF32(addGuestOffset(camPos, 4u));
            const f32 dz = actorPos.ptr()->z.get() - readGuestF32(addGuestOffset(camPos, 8u));
            const f32 fx = readGuestF32(addGuestOffset(self, 4820u));
            const f32 fy = readGuestF32(addGuestOffset(self, 4824u));
            const f32 fz = readGuestF32(addGuestOffset(self, 4828u));
            const f32 dot = std::fma(fz, dz, addF32(fx * dx, fy * dy));
            const f32 r = radiusLocal.ptr()->get();
            if (dot < (backCullOffset + (r + r))) {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x100u);
            }
        }

        if (inFrustum != 0 && zeroConst < readGuestF32(addGuestOffset(lodEntry, 0x3cu)) &&
            readGuestU8(addGuestOffset(self, 0x13b4u)) == 0u) {
            if (((readGuestU32(addGuestOffset(lodEntry, 0x10u)) >> 1) & 1u) == 0u) {
                const f32 lim = readGuestF32(addGuestOffset(lodEntry, 0x3cu)) *
                                readGuestF32(addGuestOffset(self, 0x13d8u));
                if (distSq < lim * lim) {
                    const s32 cnt = readGuestS32(addGuestOffset(self, 0xe5cu));
                    if (cnt < 0x40) {
                        u8* arr = addGuestOffset(self, 0xc5cu);
                        if (static_cast<u32>(cnt) < 0x40u)
                            writeGuestPtr(addGuestOffset(arr, static_cast<u32>(cnt * 8)), lodEntry);
                        else
                            writeGuestPtr(arr, lodEntry);
                        const u32 cnt2 = readGuestU32(addGuestOffset(self, 0xe5cu));
                        u8* distSlot = (cnt2 < 0x40u) ? addGuestOffset(arr, cnt2 * 8u + 4u)
                                                      : addGuestOffset(arr, 4u);
                        writeGuestF32(distSlot, distSq);
                        writeGuestS32(addGuestOffset(self, 0xe5cu), static_cast<s32>(cnt2) + 1);
                    }
                }
            } else {
                const s32 cnt = readGuestS32(addGuestOffset(self, 0xe5cu));
                if (cnt < 0x40) {
                    u8* arr = addGuestOffset(self, 0xc5cu);
                    if (static_cast<u32>(cnt) < 0x40u)
                        writeGuestPtr(addGuestOffset(arr, static_cast<u32>(cnt * 8)), lodEntry);
                    else
                        writeGuestPtr(arr, lodEntry);
                    const u32 cnt2 = readGuestU32(addGuestOffset(self, 0xe5cu));
                    u8* distSlot = (cnt2 < 0x40u) ? addGuestOffset(arr, cnt2 * 8u + 4u)
                                                  : addGuestOffset(arr, 4u);
                    writeGuestF32(distSlot, zeroConst);
                    writeGuestS32(addGuestOffset(self, 0xe5cu), static_cast<s32>(cnt2) + 1);
                }
            }
        }

        u32 f14 = readGuestU32(addGuestOffset(lodEntry, 0x14u));
        s32 lvl = readGuestS32(addGuestOffset(lodEntry, 0x1cu));
        if ((((f14 >> 2) & 1u) != 0u && ((f14 >> 1) & 1u) != 1u) ||
            (readGuestU32(addGuestOffset(lodEntry, 8u)) & 1u) != 0u) {
            if ((lvl == 0 || lvl == 1) && readGuestU8(addGuestOffset(self, 0x13b4u)) == 0u &&
                distSq < midDistSq) {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 4u);
                f14 = readGuestU32(addGuestOffset(lodEntry, 0x14u));
                lvl = readGuestS32(addGuestOffset(lodEntry, 0x1cu));
            }
        }

        if (((f14 >> 3) & 1u) != 0u) {
            u8* curArea = readGuestPtr(addGuestOffset(
                readGuestPtr(addGuestOffset(readGuestPtr(kMapMgrGlobalAddr), 0x11cu)), 0x88u));
            if (((readGuestU8(addGuestOffset(curArea, 0x2caf8u)) >> 1) & 1u) == 0u) {
                u8* mapObj = readGuestPtr(addGuestOffset(actor, 0x4fcu));
                if (lvl == 0 || lvl == 1 || readGuestPtr(addGuestOffset(actor, 0xfcu)) != nullptr ||
                    (mapObj != nullptr && ((readGuestU32(mapObj) >> 17) & 1u) != 0u)) {
                    writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                                  readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 8u);
                    lvl = readGuestS32(addGuestOffset(lodEntry, 0x1cu));
                }
            }
        }

        if (lvl == 0 || lvl == 1) {
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                          readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 1u);
            lvl = readGuestS32(addGuestOffset(lodEntry, 0x1cu));
        }
        if (lvl != 3 && lvl != 5) {
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                          readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x10u);
        }

        if (((readGuestU32(addGuestOffset(lodEntry, 0x14u)) >> 12) & 1u) != 0u &&
            ((readGuestU32(kLodFlagsGlobalAddr) >> 9) & 1u) != 1u &&
            readGuestS32(addGuestOffset(lodEntry, 0x1cu)) != 0 &&
            ((readGuestU32(addGuestOffset(lodEntry, 0x10u)) >> 12) & 1u) != 1u) {
            const s32 frameIdx = readGuestS32(addGuestOffset(self, 0x137cu));
            if ((frameIdx % 4) != (static_cast<s32>(idx) % 4)) {
                writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                              readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x1000u);
            }
        }

        const f32 limA = scaledRadius + padA;
        if (limA * limA < distSq) {
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                          readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x200u);
        }
        const f32 limB = scaledRadius + padB;
        if (limB * limB < distSq) {
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                          readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x800u);
        }

        if (((readGuestU32(kLodFlagsGlobalAddr) >> 15) & 1u) != 1u) {
            u8* extraObj = readGuestPtr(addGuestOffset(actor, 0x3d0u));
            if (extraObj != nullptr) {
                const f32 limE = readGuestF32(addGuestOffset(extraObj, 0x30u)) + extraDistAdd;
                if (limE * limE < distSq) {
                    writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                                  readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x400u);
                }
            }
        }

        if (maxCullDistSq < distSq) {
            writeGuestU32(addGuestOffset(lodEntry, 0x0cu),
                          readGuestU32(addGuestOffset(lodEntry, 0x0cu)) | 0x2000u);
        }

        const u32 lvlOff = static_cast<u32>(readGuestS32(addGuestOffset(lodEntry, 0x1cu)) * 4);
        writeGuestS32(addGuestOffset(levelCounts, lvlOff),
                      readGuestS32(addGuestOffset(levelCounts, lvlOff)) + 1);
        botw::abi::call<void>(0x038540c0u, self, lodEntry);

        ++idx;
    } while (static_cast<s32>(idx) < readGuestS32(addGuestOffset(self, 0x814u)));
#else
    (void)self;
    (void)camPos;
#endif
}

f32 computeActorDrawDistanceScale(u8* self, u8* actor, const u8* pos) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0385905c;

    const f32 defaultScale = readGuestF32(kDefaultScaleConstAddr);
    if ((readGuestU16(addGuestOffset(actor, 0x4a6u)) & 1u) != 0u)
        return defaultScale;

    const u8 termChar = readGuestU8(kTermCharAddr);
    bool useOverrideScale = false;

    u8* profile1 = botw::abi::call<u8*>(0x03798bf0u, actor);
    if (safeStringEquals(profile1, kScaleProfileAAddr, termChar)) {
        useOverrideScale = true;
    } else {
        u8* profile2 = botw::abi::call<u8*>(0x03798bf0u, actor);
        if (safeStringEquals(profile2, kScaleProfileBAddr, termChar)) {
            useOverrideScale = true;
        } else {
            u8* profile3 = botw::abi::call<u8*>(0x03798bf0u, actor);
            if (startsWithGuestStr(readGuestPtr(profile3), kScalePrefixAAddr, termChar) ||
                startsWithGuestStr(readGuestPtr(addGuestOffset(actor, 4u)), kScaleNamePrefixAddr,
                                   termChar) ||
                safeStringContains(addGuestOffset(actor, 4u), kScaleNameSubstrAddr, termChar)) {
                useOverrideScale = true;
            }
        }
    }

    if (useOverrideScale)
        return readGuestF32(addGuestOffset(self, 0x13bcu));

    botw::GuestLocal<SafeStringGuest> tagStr;
    tagStr.ptr()->cstr.set(kScaleTagAddr);
    tagStr.ptr()->vtable.set(kSafeStringVtable);
    if (botw::abi::call<s32>(0x0339f550u, actor, tagStr.ptr(), 0u) != 0)
        return defaultScale;

    u8* actorVt1 = readGuestPtr(addGuestOffset(actor, 0xe8u));
    if (botw::abi::call<u8*>(readGuestU32(addGuestOffset(actorVt1, 0x41cu)), actor) != nullptr) {
        u8* actorVt1b = readGuestPtr(addGuestOffset(actor, 0xe8u));
        u8* comp1 = botw::abi::call<u8*>(readGuestU32(addGuestOffset(actorVt1b, 0x41cu)), actor);
        if ((readGuestU32(addGuestOffset(comp1, 0x100u)) & 0xffu) != 0u)
            return readGuestF32(addGuestOffset(self, 0x13bcu));
    }

    u8* actorVt2 = readGuestPtr(addGuestOffset(actor, 0xe8u));
    if (botw::abi::call<u8*>(readGuestU32(addGuestOffset(actorVt2, 0x414u)), actor) != nullptr) {
        u8* actorVt2b = readGuestPtr(addGuestOffset(actor, 0xe8u));
        u8* comp2 = botw::abi::call<u8*>(readGuestU32(addGuestOffset(actorVt2b, 0x414u)), actor);
        if ((readGuestU16(addGuestOffset(comp2, 0x18u)) & 1u) != 0u)
            return readGuestF32(addGuestOffset(self, 0x13bcu));
    }

    if (readGuestPtr(addGuestOffset(actor, 0x1f4u)) == nullptr &&
        readGuestPtr(addGuestOffset(actor, 0x1f0u)) == nullptr) {
        u8* profile4 = botw::abi::call<u8*>(0x03798bf0u, actor);
        if (safeStringEquals(profile4, kScaleProfileCAddr, termChar))
            return defaultScale;

        u8* mapObj = readGuestPtr(addGuestOffset(actor, 0x4fcu));
        if (mapObj == nullptr || ((readGuestU32(mapObj) >> 27) & 1u) != 0u) {
            u8* worldMgr = readGuestPtr(kWorldMgrGlobalAddr);
            u8* cullObj = readGuestPtr(addGuestOffset(worldMgr, 0x90u));
            if (cullObj != nullptr) {
                u8* cullVt = readGuestPtr(cullObj);
                if (botw::abi::call<s32>(readGuestU32(addGuestOffset(cullVt, 0x9cu)), cullObj) !=
                    0) {
                    botw::GuestLocal<Vec3fGuest> aabbExt;
                    aabbExt.ptr()->x.set(readGuestF32(addGuestOffset(actor, 0x358u)) -
                                         readGuestF32(addGuestOffset(actor, 0x34cu)));
                    aabbExt.ptr()->y.set(readGuestF32(addGuestOffset(actor, 0x35cu)) -
                                         readGuestF32(addGuestOffset(actor, 0x350u)));
                    aabbExt.ptr()->z.set(readGuestF32(addGuestOffset(actor, 0x360u)) -
                                         readGuestF32(addGuestOffset(actor, 0x354u)));
                    const f32 radius = botw::abi::call<f32>(0x03c6fcf0u, aabbExt.ptr());
                    const f32 px = readGuestF32(pos);
                    const f32 py = readGuestF32(addGuestOffset(pos, 4u));
                    const f32 pz = readGuestF32(addGuestOffset(pos, 8u));
                    if (isSphereInFrustum(addGuestOffset(self, 3684u), px, py, pz, radius)) {
                        const f32 overrideScale = readGuestF32(addGuestOffset(self, 0x13bcu));
                        const f32 diff = defaultScale - overrideScale;
                        return (diff >= 0.0f) ? overrideScale : defaultScale;
                    }
                    return readGuestF32(addGuestOffset(self, 0x1390u));
                }
            }
            return readGuestF32(addGuestOffset(self, 0x13bcu));
        }
    }

    return defaultScale;
#else
    (void)self;
    (void)actor;
    (void)pos;
    return 0.0f;
#endif
}

void getActorLodDistances(u8* self, u8* actor, botw::be<f32>* dist1Out, botw::be<f32>* dist2Out,
                          botw::be<f32>* dist3Out) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0385905c;
    (void)self;

    u8* mapMgr = readGuestPtr(kMapMgrGlobalAddr);
    if (mapMgr == nullptr)
        return;
    u8* subMgr = readGuestPtr(addGuestOffset(mapMgr, 0x11cu));
    if (subMgr == nullptr)
        return;

    u8* mapObj = readGuestPtr(addGuestOffset(actor, 0x4fcu));
    u8* areaData = nullptr;
    if (mapObj != nullptr && ((readGuestU32(mapObj) >> 2) & 1u) == 0u) {
        if (botw::abi::call<s32>(0x0379a228u, actor) == 0) {
            const f32 d1 =
                botw::abi::call<f32>(0x0313ad04u, readGuestPtr(addGuestOffset(actor, 0x4fcu)));
            const f32 d2 = d1 + readGuestF32(kStepDistAddConstAddr);
            const f32 d3Add =
                botw::abi::call<f32>(0x0313b84cu, readGuestPtr(addGuestOffset(actor, 0x4fcu)));
            const f32 d3 = d2 + d3Add;
            if (dist1Out != nullptr)
                dist1Out->set(d1 * d1);
            if (dist2Out != nullptr)
                dist2Out->set(d2 * d2);
            if (dist3Out != nullptr)
                dist3Out->set(d3 * d3);
            return;
        }
        areaData = readGuestPtr(addGuestOffset(
            readGuestPtr(addGuestOffset(readGuestPtr(kMapMgrGlobalAddr), 0x11cu)), 0x88u));
    } else {
        areaData = readGuestPtr(addGuestOffset(subMgr, 0x88u));
    }

    if (areaData == nullptr)
        return;

    const u8 termChar = readGuestU8(kTermCharAddr);
    u8* flagsPtr = addGuestOffset(areaData, 0x2caf8u);
    u8 flags = *flagsPtr;

    if (((flags >> 2) & 1u) != 0u) {
        const u8* nameStr = readGuestPtr(addGuestOffset(actor, 4u));
        if (startsWithGuestStr(nameStr, kDistPrefix1AAddr, termChar) ||
            startsWithGuestStr(nameStr, kDistPrefix1BAddr, termChar)) {
            dist1Out->set(readGuestF32(kDistOverride1AAddr));
            if (dist2Out != nullptr)
                dist2Out->set(readGuestF32(kDistOverride1BAddr));
        }
        flags = *flagsPtr;
    }

    if (((flags >> 6) & 1u) != 0u) {
        if (safeStringEquals(addGuestOffset(actor, 4u), kDistName2Addr, termChar)) {
            dist1Out->set(readGuestF32(kDistOverride2AAddr));
            if (dist2Out != nullptr)
                dist2Out->set(readGuestF32(kDistOverride2BAddr));
        }
        flags = *flagsPtr;
    }

    if (((flags >> 3) & 1u) != 0u) {
        if (startsWithGuestStr(readGuestPtr(addGuestOffset(actor, 4u)), kDistPrefix3Addr,
                               termChar)) {
            if ((readGuestU16(addGuestOffset(actor, 0x4a6u)) & 1u) == 0u) {
                dist1Out->set(readGuestF32(kMidDistSqConstAddr));
                if (dist2Out != nullptr)
                    dist2Out->set(readGuestF32(kDistOverride3BAddr));
            } else {
                u8* mapObj2 = readGuestPtr(addGuestOffset(actor, 0x4fcu));
                if (mapObj2 != nullptr) {
                    const f32 v1 = botw::abi::call<f32>(0x03137f38u, mapObj2, 0u, 0u);
                    const f32 v2 =
                        botw::abi::call<f32>(0x037c692cu, readGuestPtr(kMapMgrGlobalAddr), mapObj2);
                    dist1Out->set(v1 * v1);
                    if (dist2Out != nullptr)
                        dist2Out->set(v2 * v2);
                } else {
                    const f32 v1 = botw::abi::call<f32>(0x03143a18u, addGuestOffset(actor, 4u),
                                                        readGuestF32(kDefaultScaleConstAddr));
                    const f32 v2 = v1 + readGuestF32(kNearThreshScaleConstAddr);
                    dist1Out->set(v1 * v1);
                    if (dist2Out != nullptr)
                        dist2Out->set(v2 * v2);
                }
            }
        }
    }

    if (readGuestU8(addGuestOffset(areaData, 2u)) != 0u) {
        u8* profileStr = botw::abi::call<u8*>(0x03798bf0u, actor);
        if (safeStringEquals(profileStr, kDistProfile4Addr, termChar)) {
            if (dist1Out != nullptr)
                dist1Out->set(readGuestF32(kDistOverride4AAddr));
            if (dist2Out != nullptr)
                dist2Out->set(readGuestF32(kDistOverride4BAddr));
        }
    }
#else
    (void)self;
    (void)actor;
    (void)dist1Out;
    (void)dist2Out;
    (void)dist3Out;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x038552e0, &ksys::evaluateActorLodLevel);
BOTW_EXPORT(0x03855d78, &ksys::updateLodEntries);
BOTW_EXPORT(0x038582b4, &ksys::computeActorDrawDistanceScale);
BOTW_EXPORT(0x03858aa4, &ksys::getActorLodDistances);
