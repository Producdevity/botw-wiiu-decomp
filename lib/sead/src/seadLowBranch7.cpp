#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool isOffsetGuestNull(const u8* base, u32 offset) {
    return static_cast<u32>(toGuestAddr(base) + offset) == 0u;
}

[[maybe_unused]] inline u8* alignUp32Ptr(u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return guestPtr((toGuestAddr(ptr) + 0x1fu) & ~0x1fu);
#else
    const uintptr_t addr = reinterpret_cast<uintptr_t>(ptr);
    return reinterpret_cast<u8*>((addr + 0x1fu) & ~static_cast<uintptr_t>(0x1fu));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline u8* placementOrAlloc(u8* base, u32 offset, u32 size) {
    return isOffsetGuestNull(base, offset) ? callPtr(0x0308e578u, size) : (base + offset);
}

[[maybe_unused]] inline void initIntrusiveList(u8* listNode) {
    u8* const inner = listNode + 0x04u;
    writeU32(listNode + 0x00u, 0u);
    writePtr(listNode + 0x08u, inner);
    writePtr(inner, inner);
}

[[maybe_unused]] inline void initTripleZero(u8* obj) {
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x08u, 0u);
}

[[maybe_unused]] inline void initPairZero(u8* obj) {
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, 0u);
}

[[maybe_unused]] inline void initSafeStringPair(u8* buf, u32 strGuestAddr) {
    writeU32(buf + 0x00u, strGuestAddr);
    writeU32(buf + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initParamMember(u8* self, u32 memberOffset, u32 vtblAddr, u32 nameAddr,
                                             u32 labelAddr, u32 descAddr, u32 initVal) {
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    botw::GuestLocal<std::array<u8, 8>> labelStr{};
    botw::GuestLocal<std::array<u8, 8>> descStr{};
    initSafeStringPair(nameStr.ptr()->data(), nameAddr);
    initSafeStringPair(labelStr.ptr()->data(), labelAddr);
    initSafeStringPair(descStr.ptr()->data(), descAddr);

    u8* const param = placementOrAlloc(self, memberOffset, 0x10u);
    if (param != nullptr) {
        callVoid(0x03acfe58u, param);
        writeU32(param + 0x08u, vtblAddr);
        callVoid(0x03acfdfcu, param, nameStr.ptr()->data(), labelStr.ptr()->data(),
                 descStr.ptr()->data(), self);
        writeU32(param + 0x0cu, initVal);
    }
}

[[maybe_unused]] inline void initFixedStringMember(u8* base, u32 offset, u32 strSize, u32 vtblOuter,
                                                   u32 vtblInner, u8 fillChar) {
    u8* const outer = placementOrAlloc(base, offset, strSize + 0x0cu);
    if (outer != nullptr) {
        u8* const inner = outer;
        if (inner != nullptr) {
            u8* const hdr = inner;
            if (hdr != nullptr) {
                writePtr(hdr + 0x00u, inner + 0x0cu);
                writeU32(hdr + 0x04u, 0x10263950u);
                writeU32(hdr + 0x08u, strSize);
                callVoid(0x030b0fbcu, hdr);
            }
            writeU32(inner + 0x04u, vtblInner);
            u8* const buf = readPtr(inner);
            writeU8(buf, fillChar);
        }
        writeU32(outer + 0x04u, vtblOuter);
    }
}

[[maybe_unused]] inline void initListNodeWithCap(u8* self, u32 offset) {
    u8* const node = placementOrAlloc(self, offset, 0x10u);
    if (node != nullptr) {
        u8* const list = node;
        if (list != nullptr) {
            writePtr(list + 0x04u, list);
            writeU32(list + 0x08u, 0u);
            writePtr(list + 0x00u, list);
        }
        writeS32(node + 0x0cu, -1);
    }
}

[[maybe_unused]] inline void initNodeLinkAndReset(u8* node, u8* owner, u8 fillChar) {
    writeU8(node + 0xdcu, 0u);
    writeU8(readPtr(node + 0x04u), fillChar);
    writeU8(readPtr(node + 0x90u), fillChar);
    writeU32(node + 0xe4u, 0u);
    writeU8(node + 0xddu, 0u);
    writeS32(node + 0xe8u, -1);
    writeU32(node + 0xe0u, 0u);
    writePtr(node + 0x00u, owner);
}

[[maybe_unused]] inline void releaseSectionItem(u8* self, u32 offset, u32 callAddr) {
    const s32 rel = readS32(self + offset);
    if (rel != 0) {
        u8* const item = self + offset + rel;
        if (item != nullptr) {
            callVoid(callAddr, item);
        }
    }
}

[[maybe_unused]] inline void releaseSectionSubItem(u8* self, u32 offset) {
    const s32 rel = readS32(self + offset);
    if (rel != 0) {
        u8* const item = self + offset + rel;
        if (item != nullptr) {
            const s32 subRel = readS32(item + 0x14u);
            u8* const subPtr = (subRel != 0) ? (item + 0x14u + subRel) : nullptr;
            callVoid(0x04347ce0u, subPtr, readU32(item + 0x0cu));
        }
    }
}

[[maybe_unused]] inline void updateAudioTrackStop(u8* ctx, u8* obj, u32 trackType, u32 mode,
                                                  u64 pos, u64* outVal) {
    botw::GuestLocal<botw::be<u64>> localPos{};
    *localPos.ptr() = pos;
    callVoid(0x03cab0b0u, ctx, pos, localPos.ptr(), trackType, mode, 0u);
    *outVal = static_cast<u64>(*localPos.ptr());
    (void)obj;
}

} // namespace

namespace sead {

void updatePadButtonFlags03b64338(u8* pad) {
    struct ButtonEntry {
        u32 strAddr;
        u32 strLen;
        u32 maskBit;
    };
    static constexpr std::array<ButtonEntry, 10> kButtonTable{{
        {0x103a6234u, 6u, 0x0001u},
        {0x103a6284u, 7u, 0x0002u},
        {0x103a6264u, 8u, 0x0004u},
        {0x103a6248u, 9u, 0x0008u},
        {0x103a62a4u, 10u, 0x0010u},
        {0x103a62c4u, 11u, 0x0020u},
        {0x103a62f0u, 12u, 0x0040u},
        {0x103a6310u, 13u, 0x0080u},
        {0x103a6330u, 14u, 0x0100u},
        {0x103a6350u, 15u, 0x0200u},
    }};
    static constexpr std::array<ButtonEntry, 10> kExtButtonTable{{
        {0x103a6234u, 6u, 0x00008000u},
        {0x103a6284u, 7u, 0x00010000u},
        {0x103a6264u, 8u, 0x00020000u},
        {0x103a6248u, 9u, 0x00040000u},
        {0x103a62a4u, 10u, 0x00080000u},
        {0x103a62c4u, 11u, 0x00100000u},
        {0x103a62f0u, 12u, 0x00200000u},
        {0x103a6310u, 13u, 0x00400000u},
        {0x103a6330u, 14u, 0x00800000u},
        {0x103a6350u, 15u, 0x01000000u},
    }};

    u32 mask = 0u;
    writeU32(pad + 0x530u, 0u);
    u8* srcA = readPtr(pad + 0x00u);
    for (size_t i = 0; i < kButtonTable.size(); ++i) {
        const auto& e = kButtonTable[i];
        if (callS32(0x03b64250u, srcA, guestPtr(e.strAddr), e.strLen) != 0) {
            mask |= e.maskBit;
            writeU32(pad + 0x530u, mask);
            if (i + 1u < kButtonTable.size()) {
                srcA = readPtr(pad + 0x00u);
            }
        }
    }

    u8* srcB = readPtr(pad + 0x04u);
    for (size_t i = 0; i < kExtButtonTable.size(); ++i) {
        const auto& e = kExtButtonTable[i];
        if (callS32(0x03b642c4u, srcB, guestPtr(e.strAddr), e.strLen) != 0) {
            mask |= e.maskBit;
            writeU32(pad + 0x530u, mask);
            if (i + 1u < kExtButtonTable.size()) {
                srcB = readPtr(pad + 0x04u);
            }
        }
    }
}

u8* constructRenderParamObj03b2e87c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x224u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03b2bcc0u, self);
    writeU32(self + 0x18u, 0x1037418cu);
    writeU32(self + 0x1cu, 0x10373ec4u);

    u8* const listA = placementOrAlloc(self, 0x1bcu, 0x0cu);
    if (listA != nullptr) {
        initTripleZero(listA);
    }
    u8* const listB = placementOrAlloc(self, 0x1c8u, 0x0cu);
    if (listB != nullptr) {
        initTripleZero(listB);
    }

    initParamMember(self, 0x1d4u, 0x103730e4u, 0x10373740u, 0x1037377cu, 0x10372ceeu,
                    readGuestU32(0x10373708u));
    initParamMember(self, 0x1e4u, 0x10373054u, 0x10373750u, 0x103737bcu, 0x10372cedu, 0u);
    initParamMember(self, 0x1f4u, 0x10373054u, 0x10373734u, 0x103737d8u, 0x10372cedu, 0u);
    initParamMember(self, 0x204u, 0x103730e4u, 0x103737ecu, 0x10373764u, 0x10372ceeu,
                    readGuestU32(0x10373544u));
    initParamMember(self, 0x214u, 0x103730e4u, 0x103737f8u, 0x1037370cu, 0x10372ceeu,
                    readGuestU32(0x103736ecu));
    return self;
}

u8* allocRenderListNode039c1b90(u8* mgr, u8* owner) {
    u8* const node = readPtr(mgr + 0x840u);
    const u8 emptyChar = readGuestU8(0x10263a00u);
    if (node != nullptr) {
        writePtr(mgr + 0x840u, readPtr(node));
    }

    u8 fillChar = emptyChar;
    if (node != nullptr) {
        callVoid(0x04211384u, node, 0xecu);
        u8* const strObjA = placementOrAlloc(node, 0x04u, 0x8cu);
        if (strObjA != nullptr) {
            initFixedStringMember(strObjA, 0x00u, 0x80u, 0x1035077cu, 0x1035074cu, emptyChar);
            fillChar = readGuestU8(0x10263a00u);
        }
        u8* const strObjB = placementOrAlloc(node, 0x90u, 0x4cu);
        if (strObjB != nullptr) {
            initFixedStringMember(strObjB, 0x00u, 0x40u, 0x10350714u, 0x103506e4u, fillChar);
        }
        u8* const flagByte = placementOrAlloc(node, 0xdcu, 1u);
        if (flagByte != nullptr) {
            writeU8(flagByte, 0u);
        }
    }

    initNodeLinkAndReset(node, owner, fillChar);
    const u32 idx = callU32(0x039c1b0cu, mgr, node);
    callVoid(0x0308e7e8u, owner + 0x27cu, idx + readU32(owner + 0x288u));
    writeU32(owner + 0x284u, readU32(owner + 0x284u) + 1u);
    writeU32(mgr + 0x848u, readU32(mgr + 0x848u) + 1u);
    return node;
}

u8* constructBloomFilter03a5f984(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x428u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> strBuf{};
    initSafeStringPair(strBuf.ptr()->data(), 0x10360868u);
    callVoid(0x03ad3140u, self, strBuf.ptr()->data(), 0u);
    writeU32(self + 0x20u, 0x10360d9cu);
    writeU32(self + 0x18cu, 0x10360e04u);
    callVoid(0x03ad417cu, self + 0x190u);
    writeU32(self + 0x1b0u, 0x103607d8u);

    u8* const cfg = placementOrAlloc(self, 0x1b4u, 8u);
    if (cfg != nullptr) {
        writeU8(cfg + 0x04u, 0u);
        writeU8(cfg + 0x05u, 1u);
        writeU32(cfg + 0x00u, 2u);
    }
    u8* const vecA = placementOrAlloc(self, 0x1bcu, 8u);
    if (vecA != nullptr) {
        initPairZero(vecA);
    }
    u8* const vecB = placementOrAlloc(self, 0x1c4u, 8u);
    if (vecB != nullptr) {
        initPairZero(vecB);
    }

    callVoid(0x04211384u, self + 0x1d8u, 4u);
    callVoid(0x03abd324u, self + 0x1dcu);
    callVoid(0x04211384u, self + 0x3c4u, 0x5cu);

    u8* const paramObj = placementOrAlloc(self, 0x3c4u, 0x5cu);
    if (paramObj != nullptr) {
        callVoid(0x03ad4ed0u, paramObj);
        writeU32(paramObj + 0x18u, 0x10360820u);

        u8* const p0 = placementOrAlloc(paramObj, 0x1cu, 0x10u);
        if (p0 != nullptr) {
            callVoid(0x03acfe58u, p0);
            writeU32(p0 + 0x08u, 0x10360598u);
        }
        u8* const p1 = placementOrAlloc(paramObj, 0x2cu, 0x10u);
        if (p1 != nullptr) {
            callVoid(0x03acfe58u, p1);
            writeU32(p1 + 0x08u, 0x10360628u);
        }
        u8* const p2 = placementOrAlloc(paramObj, 0x3cu, 0x10u);
        if (p2 != nullptr) {
            callVoid(0x03acfe58u, p2);
            writeU32(p2 + 0x08u, 0x10360598u);
        }
        u8* const p3 = placementOrAlloc(paramObj, 0x4cu, 0x10u);
        if (p3 != nullptr) {
            callVoid(0x03acfe58u, p3);
            writeU32(p3 + 0x08u, 0x10360598u);
        }
    }

    u8* const tailPair = placementOrAlloc(self, 0x420u, 8u);
    if (tailPair != nullptr) {
        initPairZero(tailPair);
    }

    writeU32(self + 0x1d0u, 0u);
    writeU8(self + 0x1dbu, 0u);
    writeU32(self + 0x1ccu, 9u);
    writeU8(self + 0x1dau, 0u);
    writeU8(self + 0x1d4u, 0u);
    writeU8(self + 0x1d9u, 1u);
    writeU8(self + 0x1d8u, 0u);

    initSafeStringPair(strBuf.ptr()->data(), 0x10360870u);
    callVoid(0x03ad41f4u, self, self + 0x190u, strBuf.ptr()->data());
    initSafeStringPair(strBuf.ptr()->data(), 0x1036087cu);
    callVoid(0x03b3f408u, self + 0x18cu, strBuf.ptr()->data());
    return self;
}

u8* constructRenderPipeline03a5c690(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1268u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x1035ffc8u);
    callVoid(0x03ad348cu, self + 0x04u);
    writeU32(self + 0x00u, 0x10360038u);
    writeU32(self + 0x24u, 0x10360058u);

    u8* const fA = placementOrAlloc(self, 0x190u, 4u);
    if (fA != nullptr) {
        writeU32(fA, 0u);
    }
    u8* const fB = placementOrAlloc(self, 0x194u, 4u);
    if (fB != nullptr) {
        writeU32(fB, 0u);
    }

    callVoid(0x03abd324u, self + 0x198u);
    callVoid(0x03b4ae70u, self + 0x380u);

    u8* const listA = placementOrAlloc(self, 0xdc4u, 0x0cu);
    if (listA != nullptr) {
        initTripleZero(listA);
    }
    writeS32(self + 0xdd0u, -1);
    writeS32(self + 0xdd4u, -1);
    callVoid(0x03a7e38cu, self + 0xdd8u);
    writeU32(self + 0xe78u, 0u);
    callVoid(0x03a7e38cu, self + 0xe7cu);

    u8* const listB = placementOrAlloc(self, 0xf1cu, 0x0cu);
    if (listB != nullptr) {
        initTripleZero(listB);
    }
    u8* const listC = placementOrAlloc(self, 0xf28u, 0x0cu);
    if (listC != nullptr) {
        initTripleZero(listC);
    }
    writeU8(self + 0xf34u, 0u);

    callVoid(0x03a75964u, self + 0xf38u);
    callVoid(0x03a777d8u, self + 0xf78u);
    callVoid(0x03a82f34u, self + 0x10e0u);

    u8* const listD = placementOrAlloc(self, 0x125cu, 0x0cu);
    if (listD != nullptr) {
        initTripleZero(listD);
    }

    botw::GuestLocal<std::array<u8, 8>> strBuf{};
    initSafeStringPair(strBuf.ptr()->data(), 0x10360010u);
    callVoid(0x03b3f408u, self, strBuf.ptr()->data());
    writeU32(self + 0x190u, readU32(self + 0x190u) | 1u);
    return self;
}

u8* constructShaderProgramObj03ac2e1c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x114u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a7e38cu, self);
    u8* const pair = placementOrAlloc(self, 0xc4u, 8u);
    if (pair != nullptr) {
        writeU32(pair + 0x00u, 0x10263a00u);
        writeU32(pair + 0x04u, 0x10263910u);
    }
    u8* const list = placementOrAlloc(self, 0xd0u, 0x0cu);
    if (list != nullptr) {
        initTripleZero(list);
    }
    writeU8(self + 0xdcu, 0xeeu);

    u8* const b0 = placementOrAlloc(self, 0xe0u, 1u);
    if (b0 != nullptr) {
        writeU8(b0, 0u);
    }
    writeU8(self + 0xe1u, 0u);
    u8* const b1 = placementOrAlloc(self, 0xe4u, 1u);
    if (b1 != nullptr) {
        writeU8(b1, 0u);
    }
    u8* const b2 = placementOrAlloc(self, 0xe5u, 1u);
    if (b2 != nullptr) {
        writeU8(b2, 0u);
    }
    u8* const b3 = placementOrAlloc(self, 0xe6u, 1u);
    if (b3 != nullptr) {
        writeU8(b3, 0u);
    }

    u8* const strObj = placementOrAlloc(self, 0xe8u, 0x2cu);
    if (strObj != nullptr) {
        initFixedStringMember(strObj, 0x00u, 0x20u, 0x1036a118u, 0x1036a0e8u,
                              readGuestU8(0x10263a00u));
    }
    callVoid(0x03a7fc84u, self, self + 0xe8u);
    callVoid(0x03ac2de8u, self);
    return self;
}

u8* constructShaderCache03ae2d98(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x58u, 0x1036d88cu);
    initTripleZero(self);
    writeU32(self + 0x10u, 0u);
    u8* const pair = placementOrAlloc(self, 0x14u, 8u);
    if (pair != nullptr) {
        initPairZero(pair);
    }

    initListNodeWithCap(self, 0x1cu);
    initListNodeWithCap(self, 0x2cu);
    initListNodeWithCap(self, 0x3cu);

    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x50u, 0u);
    u8* const flag = placementOrAlloc(self, 0x54u, 1u);
    if (flag != nullptr) {
        writeU8(flag, 0u);
    }
    writeU32(self + 0x28u, 0x34u);
    writeU32(self + 0x38u, 0x34u);
    writeU32(self + 0x48u, 0x34u);
    callVoid(0x0308e9e8u, self + 0x1cu);
    callVoid(0x0308e9e8u, self + 0x2cu);
    callVoid(0x0308e9e8u, self + 0x3cu);
    return self;
}

u8* constructRenderTargetDesc03a7c1dc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x030a594cu, self);
    writeU32(self + 0x0cu, 0x10362938u);
    writeU32(self + 0x10u, 0x10362948u);

    u8* const fA = placementOrAlloc(self, 0x14u, 4u);
    if (fA != nullptr) {
        writeU32(fA, 0u);
    }
    u8* const fB = placementOrAlloc(self, 0x18u, 4u);
    if (fB != nullptr) {
        writeU32(fB, 0u);
    }
    u8* const fC = placementOrAlloc(self, 0x1cu, 8u);
    if (fC != nullptr) {
        initPairZero(fC);
    }
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x24u, 0u);

    u8* const list = placementOrAlloc(self, 0x30u, 0x0cu);
    if (list != nullptr) {
        initTripleZero(list);
    }
    writeU16(self + 0x3cu, 0u);
    u8* const halfB = placementOrAlloc(self, 0x3eu, 2u);
    if (halfB != nullptr) {
        writeU16(halfB, 0u);
    }

    for (u32 off = 0x40u; off <= 0x58u; off += 8u) {
        u8* const pair = placementOrAlloc(self, off, 8u);
        if (pair != nullptr) {
            initPairZero(pair);
        }
    }

    botw::GuestLocal<std::array<u8, 8>> strBuf{};
    initSafeStringPair(strBuf.ptr()->data(), 0x103628e8u);
    callVoid(0x03b3f408u, self + 0x10u, strBuf.ptr()->data());
    return self;
}

u8* constructRenderQueueSet03b4cc38(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x40u, 0x103a4b10u);
    writeU32(self + 0x04u, 0x10263910u);
    writeU32(self + 0x00u, 0x103a4af8u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x0cu, 0u);

    for (u32 off = 0x10u; off <= 0x34u; off += 0x0cu) {
        u8* const entry = placementOrAlloc(self, off, 0x0cu);
        if (entry != nullptr) {
            initTripleZero(entry);
        }
    }
    return self;
}

s64 readTypedValueAsS6403fa09c8(u32 typeA, u32 typeB, const u8* src) {
    const u32 kind = (typeA == 0x18u || typeA == 0x1fu) ? typeB : typeA;
    switch (kind) {
    case 1u:
    case 2u:
    case 3u:
        return static_cast<s64>(readS8(src));
    case 4u:
        return static_cast<s64>(readU8(src));
    case 5u:
        return static_cast<s64>(readS16(src));
    case 6u:
        return static_cast<s64>(readU16(src));
    case 7u:
        return static_cast<s64>(readS32(src));
    case 8u:
    case 0x1eu:
        return static_cast<s64>(readU32(src));
    case 9u:
    case 10u:
        return static_cast<s64>(readU64(src));
    default:
        return 0ll;
    }
}

void initFileDeviceDerived042e0560(u8* self, s32 initFlag) {
    if (self == nullptr) {
        return;
    }

    u8* const base = placementOrAlloc(self, 0u, 8u);
    if (base != nullptr) {
        writeU32(base, 0x103fe8a4u);
    }
    writeU32(self + 0x0cu, 0x104022b0u);
    writeU32(self + 0x14u, 0x104022f0u);
    writeU32(self + 0x10u, 0x104022d8u);
    writeU32(self + 0x00u, 0x10402238u);
    writeU32(self + 0x08u, 0x10402298u);
    if (isOffsetGuestNull(self, 0x20u)) {
        callVoid(0x0308e578u, 4u);
    }

    writeU32(self + 0x00u, 0x1040390cu);
    writeU32(self + 0x0cu, 0x1040398cu);
    writeU32(self + 0x14u, 0x104039ccu);
    writeU32(self + 0x10u, 0x104039b4u);
    writeU32(self + 0x08u, 0x10403974u);
    if (initFlag != 0) {
        writeU32(self + 0x20u, 2u);
    }
}

void initCafeContentDevice042e8170(u8* self, s32 initFlag) {
    if (self == nullptr) {
        return;
    }

    u8* const base = placementOrAlloc(self, 0u, 8u);
    if (base != nullptr) {
        writeU32(base, 0x103fe8a4u);
    }
    writeU32(self + 0x0cu, 0x104022b0u);
    writeU32(self + 0x14u, 0x104022f0u);
    writeU32(self + 0x10u, 0x104022d8u);
    writeU32(self + 0x00u, 0x10402238u);
    writeU32(self + 0x08u, 0x10402298u);
    if (isOffsetGuestNull(self, 0x20u)) {
        callVoid(0x0308e578u, 4u);
    }

    writeU32(self + 0x00u, 0x10404500u);
    writeU32(self + 0x0cu, 0x10404578u);
    writeU32(self + 0x14u, 0x104045b8u);
    writeU32(self + 0x10u, 0x104045a0u);
    writeU32(self + 0x08u, 0x10404560u);
    if (initFlag != 0) {
        writeU32(self + 0x20u, 1u);
    }
}

u8* allocNamedSoundEntry03bc5a18(u8* mgr, const u8* nameRef) {
    if (readS32(mgr + 0x18u) == 0 || callS32(0x03bc5908u, mgr, nameRef) != 0) {
        return nullptr;
    }
    if (readU8(readPtr(nameRef)) == readGuestU8(0x10263a00u)) {
        return nullptr;
    }
    if (readS32(mgr + 0x10u) >= readS32(mgr + 0x1cu)) {
        return nullptr;
    }

    u8* const node = readPtr(mgr + 0x14u);
    if (node == nullptr) {
        callVoid(0x0308e7e8u, mgr + 0x08u, guestPtr(0x180u));
        writeS32(mgr + 0x10u, readS32(mgr + 0x10u) + 1);
        return nullptr;
    }

    writePtr(mgr + 0x14u, readPtr(node));
    callVoid(0x03bc4ae4u, node);
    writeU32(node + 0x184u, 0u);
    writeU32(node + 0x180u, 0u);
    callVoid(0x0308e7e8u, mgr + 0x08u, node + 0x180u);
    writeS32(mgr + 0x10u, readS32(mgr + 0x10u) + 1);

    const u32 initFn = readU32(readPtr(node + 0x08u) + 0x14u);
    callVoid(initFn, node, nameRef);
    return node;
}

void initGraphicsCtxObj04307234(u8* self, s32 initFlag) {
    if (self == nullptr) {
        return;
    }

    botw::GuestLocal<botw::be<s32>> flagLocal{};
    *flagLocal.ptr() = initFlag;
    callVoid(0x0405b640u, self, flagLocal.ptr());
    writeU32(self + 0x00u, 0x104491a0u);

    u8* body = self + 0x10u;
    if (isOffsetGuestNull(self, 0x10u)) {
        u8* const sysPtr = callPtr(0x0434d168u, guestPtr(0x1045cc14u));
        u8* const heap = readPtr(readPtr(sysPtr) + 0x2cu);
        body = callPtr(readU32(readPtr(heap) + 0x14u), heap, 0xd0u);
    }
    if (body != nullptr) {
        if (isOffsetGuestNull(body, 0x00u)) {
            callVoid(0x0308e578u, 2u);
        }
        if (isOffsetGuestNull(body, 0x70u)) {
            callVoid(0x0308e578u, 2u);
        }
        if (isOffsetGuestNull(body, 0x90u)) {
            callVoid(0x0308e578u, 2u);
        }
        if (isOffsetGuestNull(body, 0x95u)) {
            callVoid(0x0308e578u, 1u);
        }
        if (isOffsetGuestNull(body, 0xb0u)) {
            callVoid(0x0308e578u, 2u);
        }
        if (isOffsetGuestNull(body, 0xb5u)) {
            callVoid(0x0308e578u, 1u);
        }
    }

    if (initFlag != 0 && readU8(self + 0xa6u) != 0u) {
        botw::GuestLocal<u8> argFlag{};
        *argFlag.ptr() = 1u;
        callVoid(0x043070c0u, self, argFlag.ptr());
    }
}

u8* lookupActiveResourceItem03b36988(u8* self, u32 tableIdx, s32 entryIdx) {
    u8* slotPtr = self + 0x4bcu;
    if (tableIdx < 0x80u) {
        slotPtr += tableIdx * 4u;
    }
    const u32 bucketIdx = readU32(slotPtr);
    u8* const container = readPtr(self + 0x2acu);

    u8* result = nullptr;
    if (entryIdx >= 0) {
        u8* entryMeta = readPtr(container + 0x0cu);
        const u32 count = readU32(container + 0x08u);
        const u16 maxSub = (bucketIdx < count) ? readU16(entryMeta + bucketIdx * 4u + 2u)
                                               : readU16(entryMeta + 2u);
        if (entryIdx < static_cast<s32>(maxSub)) {
            if (bucketIdx < count) {
                entryMeta += bucketIdx * 4u;
            }
            const u32 idx = static_cast<u32>(readU16(entryMeta)) + static_cast<u32>(entryIdx);
            u8* itemSlot = nullptr;
            if (idx < readU32(container + 0x10u)) {
                itemSlot = readPtr(container + 0x14u) + idx * 4u;
            }
            result = readPtr(itemSlot);
        }
    }

    if (readGuestU32(0x10490ba8u) == 0u) {
        writeGuestU32(0x10490ba8u, 1u);
        writeGuestU32(0x10493bd0u, 0x103744ecu);
    }

    if (result != nullptr) {
        const u32 checkFn = readU32(readPtr(result + 0x18u) + 0x4cu);
        if (callU32(checkFn, result) == 0u) {
            result = nullptr;
        }
    }
    return result;
}

u8* constructControllerMgr040a3858(u8* self, const u8* paramPtr) {
    const s32 initFlag = readS32(paramPtr);
    if (self == nullptr) {
        u8* const sysPtr = callPtr(0x0434d168u, guestPtr(0x1045cc14u));
        u8* const heap = readPtr(readPtr(sysPtr) + 0x2cu);
        self = callPtr(readU32(readPtr(heap) + 0x14u), heap, 0xf0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x103fe8a4u);
    writeU32(self + 0x00u, 0x1040aff0u);
    if (isOffsetGuestNull(self, 0x28u)) {
        callVoid(0x0308e578u, 1u);
    }
    if (isOffsetGuestNull(self, 0x29u)) {
        callVoid(0x0308e578u, 1u);
    }
    if (isOffsetGuestNull(self, 0x70u)) {
        callVoid(0x0308e578u, 1u);
    }
    if (isOffsetGuestNull(self, 0xd9u)) {
        callVoid(0x0308e578u, 1u);
    }

    if (initFlag != 0) {
        if (readGuestF32(0x1040af88u) == readF32(self + 0x24u)) {
            writeU32(self + 0x24u, readGuestU32(0x1040af9cu));
        }
        if (readS32(self + 0xbcu) == -1) {
            writeS32(self + 0xbcu, 4);
        }
        if (readS32(self + 0xc0u) == -1) {
            writeS32(self + 0xc0u, 0x0c);
        }
    }
    return self;
}

u8* constructThreadArray04242230(u8* self, const u8* paramPtr) {
    const u32 initVal = readU32(paramPtr);
    if (self == nullptr) {
        u8* const sysPtr = callPtr(0x0434d168u, guestPtr(0x1045cc14u));
        u8* const heap = readPtr(readPtr(sysPtr) + 0x2cu);
        self = callPtr(readU32(readPtr(heap) + 0x14u), heap, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<botw::be<u32>, 6>> args{};
    u8* const argsBase = reinterpret_cast<u8*>(args.ptr()->data());
    static constexpr std::array<u32, 6> kOffsets{{0x00u, 0x08u, 0x10u, 0x48u, 0x54u, 0x60u}};
    static constexpr std::array<u32, 5> kCheckOffsets{{0x04u, 0x0cu, 0x40u, 0x4cu, 0x58u}};

    for (size_t i = 0; i < kOffsets.size(); ++i) {
        writeU32(argsBase + i * 4u, initVal);
        callVoid(0x03f9c1c4u, self + kOffsets[i], argsBase + i * 4u);
        if (i < kCheckOffsets.size() && isOffsetGuestNull(self, kCheckOffsets[i])) {
            callVoid(0x0308e578u, 4u);
        }
    }
    return self;
}

} // namespace sead

BOTW_EXPORT(0x03b64338, &sead::updatePadButtonFlags03b64338);
BOTW_EXPORT(0x03b2e87c, &sead::constructRenderParamObj03b2e87c);
BOTW_EXPORT(0x039c1b90, &sead::allocRenderListNode039c1b90);
BOTW_EXPORT(0x03a5f984, &sead::constructBloomFilter03a5f984);
BOTW_EXPORT(0x03a5c690, &sead::constructRenderPipeline03a5c690);
BOTW_EXPORT(0x03ac2e1c, &sead::constructShaderProgramObj03ac2e1c);
BOTW_EXPORT(0x03ae2d98, &sead::constructShaderCache03ae2d98);
BOTW_EXPORT(0x03a7c1dc, &sead::constructRenderTargetDesc03a7c1dc);
BOTW_EXPORT(0x03b4cc38, &sead::constructRenderQueueSet03b4cc38);
BOTW_EXPORT(0x03fa09c8, &sead::readTypedValueAsS6403fa09c8);
BOTW_EXPORT(0x042e0560, &sead::initFileDeviceDerived042e0560);
BOTW_EXPORT(0x042e8170, &sead::initCafeContentDevice042e8170);
BOTW_EXPORT(0x03bc5a18, &sead::allocNamedSoundEntry03bc5a18);
BOTW_EXPORT(0x04307234, &sead::initGraphicsCtxObj04307234);
BOTW_EXPORT(0x03b36988, &sead::lookupActiveResourceItem03b36988);
BOTW_EXPORT(0x040a3858, &sead::constructControllerMgr040a3858);
BOTW_EXPORT(0x04242230, &sead::constructThreadArray04242230);
