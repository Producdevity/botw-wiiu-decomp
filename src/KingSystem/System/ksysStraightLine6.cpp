#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "gfx/seadGraphicsContext.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline void initArchiveRequestBase(u8* req, u8 flag0, u8 flag1, u8 mode,
                                                    u32 handleId, u32 cb0Addr, u32 cb2Addr,
                                                    u32 dataVal) {
    writeU8(req + 0x00u, flag0);
    writeU8(req + 0x01u, flag1);
    writeU8(req + 0x02u, mode);
    writeU32(req + 0x04u, handleId);
    writeU32(req + 0x08u, 0u);
    writeU32(req + 0x0cu, cb0Addr);
    writeU32(req + 0x10u, 0u);
    writeU32(req + 0x14u, 0u);
    writeU32(req + 0x18u, cb2Addr);
    writeU32(req + 0x1cu, 0x10263a00u);
    writeU32(req + 0x20u, 0x10263910u);
    writeU32(req + 0x24u, 0x102d03a8u);
    writeU8(req + 0x28u, 1u);
    writeU8(req + 0x29u, 0u);
    writeU8(req + 0x2au, 0u);
    writeU8(req + 0x2bu, 1u);
    writeU8(req + 0x2cu, 0u);
    writeU32(req + 0x30u, 0u);
    writeU32(req + 0x34u, 0u);
    writeU32(req + 0x38u, 0u);
    writeU32(req + 0x3cu, 0x10263a00u);
    writeU32(req + 0x40u, 0x10263910u);
    writeU32(req + 0x44u, 0u);
    writeU32(req + 0x48u, 0x10263a00u);
    writeU32(req + 0x4cu, 0x10263910u);
    writeU32(req + 0x50u, 0u);
    writeU32(req + 0x54u, dataVal);
    writeU32(req + 0x58u, 0u);
    writeU32(req + 0x5cu, 0u);
    writeU32(req + 0x60u, 0x10263a00u);
    writeU32(req + 0x64u, 0x10263910u);
}

[[maybe_unused]] inline void formatResourceSlotError(u8* owner, u8* resArg) {
    botw::GuestLocal<std::array<u8, 80>> msg{};
    initFixedSafeString(msg->data(), 0x40u, 0x10319a00u);
    if (resArg != nullptr) {
        callVoid(readGuestU32(readU32(resArg + 0x08u) + 0x1cu), resArg + 0x04u);
        static constexpr std::array<u32, 4> kNames = {
            0x103199a8u,
            0x103199b0u,
            0x103199a0u,
            0x103199b8u,
        };
        const u8 idx = readU8(resArg + 0x54u);
        const u32 nameAddr = (idx < 4u) ? kNames[idx] : 0u;
        callVoid(0x030b0e10u, msg.ptr(), guestPtr(0x10319ae4u), readPtr(resArg + 0x04u),
                 readU32(owner + 0x00u), readU32(resArg + 0x60u) & 1u, guestPtr(nameAddr), owner,
                 readU32(owner + 0x04u));
        return;
    }
    callVoid(0x030b0e10u, msg.ptr(), guestPtr(0x10319ac8u), readU32(owner + 0x00u), owner,
             readU32(owner + 0x04u));
}

} // namespace

namespace ksys {

void setupEffectPass039b19e4(u8* owner, u8* drawCtx, u8* desc) {
    u8* mgr = readPtr(owner + 0x1f0u);
    const u32 idx = readU8(desc);
    u8* entry = readPtr(mgr + 0x08u);
    if (idx < readU32(mgr + 0x04u)) {
        entry += idx * 0x3444u;
    }
    u8* target = readPtr(entry + 0x2e5cu);

    botw::GuestLocal<be<u32>> maskOut(0x20u);
    const u32 active = callU32(0x039bd5dcu, desc, 0u, maskOut.ptr());
    const u32 val0 = readU32(target + 0x1e00u);
    const u32 val8 = readU32(target + 0x1e08u);

    callVoid(0x03976bacu, target, drawCtx, 0u);
    callVoid(0x039b18a8u, owner, drawCtx, desc, target + 0x78cu, 0u, val0, val8);

    if (active != 0u) {
        callVoid(0x03a779a4u, target + 0x7ccu, drawCtx);
        u32 mode = 9u;
        if (((readU8(owner + 0x1094u) >> 4) & 1u) != 0u) {
            mode = 0x14u;
        }
        callVoid(0x03a086d0u, readPtr(owner + 0x1f0u), drawCtx, readU8(desc), mode, 0u);

        u8* mgr2 = readPtr(owner + 0x1f0u);
        const u32 idx2 = readU8(desc);
        u8* entry2 = readPtr(mgr2 + 0x08u);
        if (idx2 < readU32(mgr2 + 0x04u)) {
            entry2 += idx2 * 0x3444u;
        }
        writePtr(desc + 0x5cu, entry2 + 0xc94u);

        botw::GuestLocal<GuestSafeString> labelStr;
        labelStr->cstr = 0x1034c6d0u;
        labelStr->vtbl = 0x10263910u;
        callVoid(0x03977568u, target, drawCtx, labelStr.ptr(), 0u);
        callVoid(0x03976bacu, target, drawCtx, 0u);

        labelStr->cstr = 0x1034c6e8u;
        labelStr->vtbl = 0x10263910u;
        botw::GuestLocal<be<u32>> flagArg(0x20u);
        u8* elemPtr = callPtr(0x039bd5ccu, desc, 0u);

        botw::GuestLocal<std::array<u8, 64>> drawInfo{};
        callVoid(0x0399c408u, drawInfo.ptr(), labelStr.ptr(), elemPtr, flagArg.ptr(), 2u, 0u, 0x21u,
                 0xffffu);
        writeU32(drawInfo->data() + 0x24u, readU32(target + 0x1e00u));
        writeU32(drawInfo->data() + 0x28u, readU32(target + 0x1e04u));
        writeU32(drawInfo->data() + 0x34u, 6u);
        callVoid(0x0399be9cu, desc, drawCtx, drawInfo.ptr());
    }

    callVoid(0x039bd008u, desc, drawCtx, readPtr(owner + 0x1f0u), 0x16u, 2u, val8 & 0xfffffff0u,
             0u);
}

void loadActorModel03274af0(u8* heap) {
    botw::GuestLocal<std::array<u8, 88>> req1{};
    u8* r1 = req1->data();
    writeU8(r1 + 0x00u, 1u);
    writeU8(r1 + 0x01u, 1u);
    writeU32(r1 + 0x04u, 0u);
    callVoid(0x037e5bfcu, r1 + 0x08u);

    writeU8(r1 + 0x01u, 1u);
    writeU8(r1 + 0x00u, 1u);

    botw::GuestLocal<GuestSafeString> extStr;
    extStr->cstr = 0x1029d488u;
    extStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r1 + 0x10u, extStr.ptr());

    writeU8(r1 + 0x24u, 0u);
    botw::GuestLocal<GuestSafeString> pathStr;
    pathStr->cstr = readGuestU32(0x1046d648u);
    pathStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r1 + 0x50u, pathStr.ptr());
    writeU32(r1 + 0x28u, 0x100u);

    botw::GuestLocal<std::array<u8, 292>> loadHandle{};
    callVoid(0x034eeb00u, loadHandle.ptr());

    botw::GuestLocal<be<u32>> zeroOut(0u);
    callVoid(0x037eff94u, readGuestPtr(0x1047c3c8u), loadHandle.ptr(), zeroOut.ptr());
    callVoid(0x034ef34cu, loadHandle.ptr(), req1.ptr());

    botw::GuestLocal<std::array<u8, 80>> req2{};
    u8* r2 = req2->data();
    callVoid(0x037e5bfcu, r2);
    extStr->cstr = 0x1029d488u;
    extStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r2 + 0x08u, extStr.ptr());
    writePtr(r2 + 0x3cu, loadHandle->data() + 0x0cu);
    writeU8(r2 + 0x16u, 1u);

    u8* objMem = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* resHandle = nullptr;
    if (objMem != nullptr) {
        resHandle = callPtr(0x037e5ec0u, objMem);
    }
    writeGuestU32(0x1046d63cu, toGuestAddr(resHandle));

    botw::GuestLocal<GuestSafeString> modelPath;
    modelPath->cstr = readGuestU32(0x1046d644u);
    modelPath->vtbl = 0x10263910u;
    u8* loaded = callPtr(0x037e6210u, resHandle, modelPath.ptr(), req2.ptr(), 0u);

    if (readGuestU32(0x10492838u) == 0u) {
        writeGuestU32(0x10492838u, 1u);
        writeGuestU32(0x104928c4u, 0x1029d17cu);
    }

    if (loaded != nullptr && callU32(readGuestU32(readU32(loaded) + 0x0cu), loaded) == 0u) {
        loaded = nullptr;
    }
    writeGuestU32(0x1046d640u, toGuestAddr(loaded));

    callVoid(0x037e5be8u, req2.ptr(), 0u);
    callVoid(0x034eedf4u, loadHandle.ptr(), 2u);
    callVoid(0x037e5be8u, r1 + 0x08u, 0u);
}

void drawDebugBox035705b0(u8* owner, sead::DrawContext* drawCtx, u8* paramA, u8* paramB) {
    if (readU32(owner + 0x288u) == 0u) {
        return;
    }

    if (readU8(owner + 0x28cu) != 0u) {
        botw::GuestLocal<sead::GraphicsContext> graphics;
        sead::GraphicsContext::construct(graphics.ptr());
        graphics->mPolygonControl = (graphics->mPolygonControl & ~1u) | 2u;
        graphics->mDepthStencilControl = graphics->mDepthStencilControl | 6u;
        graphics->apply(drawCtx);
    }

    botw::GuestLocal<std::array<u8, 20>> drawer{};
    callVoid(0x030a50b4u, drawer.ptr(), drawCtx);
    callVoid(0x03bb6798u, drawer.ptr(), paramA, paramB);
    callVoid(0x030a51d8u, drawer.ptr());

    if ((readU32(owner + 0x288u) & 1u) != 0u && readU8(owner + 0x1e8u) != 0u) {
        const f32 minX = readF32(owner + 0x1ecu);
        const f32 minY = readF32(owner + 0x1f0u);
        const f32 minZ = readF32(owner + 0x1f4u);
        const f32 maxX = readF32(owner + 0x1f8u);
        const f32 maxY = readF32(owner + 0x1fcu);
        const f32 maxZ = readF32(owner + 0x200u);
        const f32 half = readGuestF32(0x102e389cu);

        const f32 cx = (minX + maxX) * half;
        const f32 cy = (minY + maxY) * half;
        const f32 cz = (minZ + maxZ) * half;

        const u32 c0 = readGuestU32(0x1054a54cu);
        const u32 c1 = readGuestU32(0x1054a550u);
        const u32 c2 = readGuestU32(0x1054a554u);
        const u32 c3 = readGuestU32(0x1054a558u);

        botw::GuestLocal<std::array<u8, 68>> box{};
        u8* b = box->data();
        writeF32(b + 0x00u, cx);
        writeF32(b + 0x04u, cy);
        writeF32(b + 0x08u, cz);
        writeF32(b + 0x0cu, maxX - minX);
        writeF32(b + 0x10u, maxY - minY);
        writeF32(b + 0x14u, maxZ - minZ);
        writeU32(b + 0x18u, c0);
        writeU32(b + 0x1cu, c1);
        writeU32(b + 0x20u, c2);
        writeU32(b + 0x24u, c3);
        writeU32(b + 0x28u, c0);
        writeU32(b + 0x2cu, c1);
        writeU32(b + 0x30u, c2);
        writeU32(b + 0x34u, c3);
        writeF32(b + 0x38u, cx);
        writeF32(b + 0x3cu, cy);
        writeF32(b + 0x40u, cz);
        callVoid(0x030a53a8u, drawer.ptr(), box.ptr());
    }

    callVoid(0x030a5218u, drawer.ptr());
    callVoid(0x030a5120u, drawer.ptr(), 2u);
}

void dtor03640a14(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x10300804u);
    callVoid(0x0420cd64u, self + 0x3c620u, 7u, 0x104u, 0x0364e154u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x3c310u, 4u, 0xc4u, 0x0364e168u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x3940cu, 0x3bu, 0xccu, 0x0364e17cu, 0u, 0u);

    if (static_cast<u32>(toGuestAddr(self) + 0x392a4u) != 0u) {
        callVoid(0x0420cd64u, self + 0x39354u, 4u, 0x1cu, 0x0364e190u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x39314u, 4u, 0x10u, 0x0364e1a4u, 0u, 0u);
    }

    callVoid(0x0420cd64u, self + 0x391b4u, 4u, 0x3cu, 0x0364e1b8u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x19cu, 0xcfu, 0x468u, 0x0364e1f4u, 0u, 0u);

    if (static_cast<u32>(toGuestAddr(self) + 0x10u) != 0u) {
        callVoid(0x0420cd64u, self + 0xc0u, 4u, 0x1cu, 0x0364e190u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0x80u, 4u, 0x10u, 0x0364e1a4u, 0u, 0u);
    }

    callVoid(0x03670f78u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void selectDebugColor03980100(u8* unusedCtx, u8* outColor, u8* obj, u8* argA, u8* argB) {
    (void)unusedCtx;
    botw::GuestLocal<std::array<be<u32>, 4>> rgba{};
    auto loadPalette = [&](u32 baseAddr) {
        (*rgba)[0] = readGuestU32(baseAddr + 0x00u);
        (*rgba)[1] = readGuestU32(baseAddr + 0x04u);
        (*rgba)[2] = readGuestU32(baseAddr + 0x08u);
        (*rgba)[3] = readGuestU32(baseAddr + 0x0cu);
    };

    loadPalette(0x1054a4fcu);
    const u32 key = callU32(0x0397e5f0u, obj, argA, argB);
    u8* sub = obj + 0xfcu;

    if (callU32(0x0397e600u, sub, key) != 0u) {
        loadPalette(0x1054a53cu);
    } else if (callU32(0x0397e054u, sub) != 0u) {
        loadPalette(0x1054a52cu);
    } else if (callU32(0x039800acu, sub) != 0u) {
        loadPalette(0x1054a56cu);
    } else if (callU32(0x0397e0a8u, sub) != 0u) {
        loadPalette(0x1054a55cu);
    }

    botw::GuestLocal<std::array<u8, 112>> tmpColor{};
    callVoid(0x03a72f04u, tmpColor.ptr(), rgba.ptr());
    callVoid(0x03a72fecu, outColor, tmpColor.ptr());
}

void logAIState03272ef0(u8* owner) {
    u8* actor = readPtr(owner + 0x00u);
    if (readGuestU32(0x1048823cu) == 0u) {
        writeGuestU32(0x1048823cu, 1u);
        writeGuestU32(0x10488240u, 0x1029cd8cu);
    }
    if (actor == nullptr) {
        return;
    }
    if (callU32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0u) {
        return;
    }

    callVoid(0x033af4acu, actor);

    botw::GuestLocal<std::array<u8, 1668>> buf{};
    callVoid(0x0420cbd8u, buf.ptr(), 0x20u, 0x34u, 0x03273da4u);
    writeU32(buf->data() + 0x680u, 0u);

    u8* nameSafeStr = callPtr(0x033aeb20u, actor);
    botw::GuestLocal<GuestSafeString> actorNameStr;
    actorNameStr->cstr = readU32(nameSafeStr);
    actorNameStr->vtbl = 0x10263910u;

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x1029cfa8u;
    keyStr->vtbl = 0x10263910u;

    callVoid(readGuestU32(0x1026392cu), actorNameStr.ptr());
    callVoid(0x030ec604u, buf.ptr(), guestPtr(static_cast<u32>(actorNameStr->cstr)), keyStr.ptr(),
             0u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 12>> vecA{};
    callVoid(0x033aeb28u, actor, vecA.ptr());
    keyStr->cstr = 0x1029cf9cu;
    keyStr->vtbl = 0x10263910u;
    callVoid(0x030ec7dcu, buf.ptr(), vecA.ptr(), keyStr.ptr(), 0xffffffffu);

    botw::GuestLocal<std::array<u8, 12>> vecB{};
    callVoid(0x033aedc8u, actor, vecB.ptr());
    keyStr->cstr = 0x1029cf90u;
    keyStr->vtbl = 0x10263910u;
    callVoid(0x030ec7dcu, buf.ptr(), vecB.ptr(), keyStr.ptr(), 0xffffffffu);

    callVoid(0x037b8284u, owner, guestPtr(0x1029cf88u), buf.ptr());
    callVoid(0x0420cd64u, buf.ptr(), 0x20u, 0x34u, 0x03273e40u, 0u, 0u);
}

void initTextureTarget0326fb28(u8* owner, u8 flagByte, u8* parent, u8* heap) {
    if (heap == nullptr) {
        return;
    }

    writeU8(owner + 0x06u, flagByte);
    writePtr(owner + 0x18u, parent);
    u8* tex = owner + 0x150u;
    writeU32(owner + 0x20u, 0u);
    writeU32(owner + 0x1cu, 0u);
    callVoid(0x03a7e618u, tex, 1u, 1u, 0x18u, 4u, 1u, 1u, 1u, 0u, 1u);

    u8* texHeap = readPtr(owner + 0x188u);
    u8* texArg = readPtr(owner + 0x1a0u);
    u8* mem = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    if (mem != nullptr) {
        callVoid(0x03a4d9f4u, mem);
        writeU32(mem + 0x18u, 0x1029c0e8u);
    }

    botw::GuestLocal<std::array<be<u32>, 3>> allocInfo{};
    callVoid(0x03a4db98u, mem, texHeap, heap, texArg, 0u);
    callVoid(0x03a4d844u, allocInfo.ptr(), mem, 0u);
    writeU32(owner + 0x1f8u, static_cast<u32>((*allocInfo)[2]));
    writeU32(owner + 0x1f4u, static_cast<u32>((*allocInfo)[1]));
    writeU32(owner + 0x1f0u, static_cast<u32>((*allocInfo)[0]));

    if (static_cast<u32>((*allocInfo)[0]) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 3>> texAlloc{};
        (*texAlloc)[0] = (*allocInfo)[0];
        (*texAlloc)[1] = (*allocInfo)[1];
        (*texAlloc)[2] = (*allocInfo)[2];
        callVoid(0x03a7e6f8u, tex, texAlloc.ptr(), 0u);
        callVoid(0x0326f6a4u, owner);

        u8* texHandle = callPtr(0x03aee3d4u, owner + 0x8cu, tex, 0u);
        writePtr(owner + 0x88u, texHandle);

        botw::GuestLocal<GuestSafeString> str;
        str->cstr = readGuestU32(0x1046d638u);
        str->vtbl = 0x10263910u;
        callVoid(0x039865b4u, readPtr(readPtr(owner + 0x18u) + 0x330u), texHandle, str.ptr());
    }
}

void playRandomSound0358fd38(u8* owner, u32 unusedParam, u8* strArg, u32 idxOffset) {
    (void)unusedParam;
    if (readPtr(owner + 0x08u) == nullptr) {
        return;
    }

    callVoid(readGuestU32(readU32(strArg + 0x04u) + 0x1cu), strArg);
    const u32 hash = callU32(0x030c5d30u, readPtr(strArg));

    botw::GuestLocal<std::array<u8, 80>> soundName{};
    initFixedSafeString(soundName->data(), 0x40u, 0x102e6580u);

    const u32 suffixIdx = (hash + idxOffset) % 7u;
    callVoid(0x030b0e10u, soundName.ptr(), guestPtr(0x102e6684u), guestPtr(0x102e668cu), suffixIdx);

    u8* soundMgr = readGuestPtr(readGuestU32(0x1047c390u) + 0x30u);
    botw::GuestLocal<std::array<u8, 16>> handle{};
    callVoid(0x03bdd5d4u, handle.ptr());

    if (callU32(0x03ba93b0u, handle.ptr(), soundMgr + 0x14u, soundName.ptr(), 0u) != 0u) {
        callVoid(0x0358f9f0u, owner);

        botw::GuestLocal<std::array<u8, 12>> playOpt{};
        writeU32(playOpt->data() + 0x00u, 0u);
        writeU32(playOpt->data() + 0x04u, 0u);
        writeU16(playOpt->data() + 0x08u, 3u);

        u8* optCtx = callPtr(0x03bb14d8u);
        if (optCtx != nullptr) {
            writeU32(playOpt->data() + 0x00u, callU32(0x03bc154cu, optCtx, guestPtr(0x10557d40u)));
        }

        const u64 playRes =
            callU64(0x03ba90e0u, readPtr(owner + 0x08u), handle.ptr(), playOpt.ptr(), 0u);
        writeU32(owner + 0x0cu, static_cast<u32>(playRes >> 32));
        writeU32(owner + 0x10u, static_cast<u32>(playRes));
        callVoid(0x0358fa40u, readGuestF32(0x102e6674u), owner, owner + 0x0cu, 1u);
    }
}

u8* ctor032f6ecc(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x19cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x102ac95cu);
    callVoid(0x04211384u, self + 0x04u, 0x10u);
    callVoid(0x04211384u, self + 0x14u, 0x10u);
    callVoid(0x04211384u, self + 0x24u, 0x10u);
    callVoid(0x04211384u, self + 0x34u, 0x30u);
    callVoid(0x0420cbd8u, self + 0x34u, 4u, 0x0cu, 0x032f8c34u);
    callVoid(0x04211384u, self + 0x64u, 0x10u);
    callVoid(0x04211384u, self + 0x74u, 0x10u);
    callVoid(0x04211384u, self + 0x84u, 0x10u);
    callVoid(0x04211384u, self + 0x94u, 0x30u);
    callVoid(0x0420cbd8u, self + 0x94u, 4u, 0x0cu, 0x032f8c34u);
    callVoid(0x0420cbd8u, self + 0xc4u, 4u, 0x14u, 0x032f6a1cu);
    callVoid(0x04211384u, self + 0x114u, 0x30u);
    callVoid(0x0420cbd8u, self + 0x114u, 4u, 0x0cu, 0x032f8c34u);
    callVoid(0x04211384u, self + 0x144u, 0x30u);
    callVoid(0x0420cbd8u, self + 0x144u, 4u, 0x0cu, 0x032f8c34u);
    callVoid(0x04211384u, self + 0x174u, 0x10u);

    writeU32(self + 0x184u, 0u);
    u8* node = self + 0x188u;
    if (static_cast<u32>(toGuestAddr(self) + 0x188u) == 0u) {
        node = callPtr(0x0308e578u, 4u);
    }
    if (node != nullptr) {
        writeU32(node, 0u);
    }

    const u32 c0 = readGuestU32(0x102ac7f4u);
    const u32 c1 = readGuestU32(0x102ac7f8u);
    const u32 c2 = readGuestU32(0x102ac830u);
    writeU32(self + 0x18cu, c1);
    writeU32(self + 0x190u, c0);
    writeU32(self + 0x194u, c1);
    writeU32(self + 0x198u, c2);
    return self;
}

u32 tryAcquireResourceSlot0378cc80(u8* owner, u8* resArg) {
    u8* mutex = owner + 0x220u;
    callVoid(0x030bb668u, mutex);

    if (readU32(owner + 0x08u) != 0u) {
        writeU32(owner + 0x08u, 0u);
    }

    if (readU32(owner + 0x04u) == 0x105597b8u) {
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }

    if (readU32(owner + 0x04u) == 0u) {
        formatResourceSlotError(owner, resArg);
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }

    if (readU32(owner + 0x00u) != 1u) {
        formatResourceSlotError(owner, resArg);
    }

    writePtr(owner + 0x08u, resArg);
    writeU32(owner + 0x00u, 2u);
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

void logAIAction03277c88(u8* owner) {
    u8* actor = readPtr(owner + 0x00u);
    if (readGuestU32(0x10486348u) == 0u) {
        writeGuestU32(0x10486348u, 1u);
        writeGuestU32(0x104864bcu, 0x1029da30u);
    }
    if (actor == nullptr) {
        return;
    }
    if (callU32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor) == 0u) {
        return;
    }

    botw::GuestLocal<be<u32>> valA(0x0eu);
    botw::GuestLocal<be<u32>> valB(0x29u);
    callVoid(0x032779a0u, owner, valA.ptr(), valB.ptr());
    callVoid(0x03277914u, owner, 1u);

    u8* sub = callPtr(0x03799d7cu, readPtr(owner + 0x00u), 0u);
    if (sub != nullptr) {
        callVoid(0x031983c8u, sub, 0u);
        callVoid(0x03197e04u, sub, 0u);
    }

    botw::GuestLocal<std::array<u8, 1668>> buf{};
    callVoid(0x0420cbd8u, buf.ptr(), 0x20u, 0x34u, 0x0327a1b0u);
    writeU32(buf->data() + 0x680u, 0u);

    u8* nameSafeStr = callPtr(readGuestU32(readU32(actor + 0xe8u) + 0x524u), actor);
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x1029dcb4u;
    keyStr->vtbl = 0x10263910u;
    callVoid(readGuestU32(readU32(nameSafeStr + 0x04u) + 0x1cu), nameSafeStr);
    callVoid(0x030ec604u, buf.ptr(), readPtr(nameSafeStr), keyStr.ptr(), 0u, 0xffffffffu);

    botw::GuestLocal<GuestSafeString> stateStr;
    stateStr->cstr = readGuestU32(0x10549fecu);
    stateStr->vtbl = 0x10263910u;
    callVoid(readGuestU32(readU32(actor + 0xe8u) + 0x62cu), actor, stateStr.ptr());
    keyStr->cstr = 0x1029dcc0u;
    keyStr->vtbl = 0x10263910u;
    callVoid(readGuestU32(static_cast<u32>(stateStr->vtbl) + 0x1cu), stateStr.ptr());
    callVoid(0x030ec604u, buf.ptr(), guestPtr(static_cast<u32>(stateStr->cstr)), keyStr.ptr(), 0u,
             0xffffffffu);

    botw::GuestLocal<std::array<u8, 12>> vecA{};
    callVoid(readGuestU32(readU32(actor + 0xe8u) + 0x52cu), actor, vecA.ptr());
    keyStr->cstr = 0x1029dca8u;
    keyStr->vtbl = 0x10263910u;
    callVoid(0x030ec7dcu, buf.ptr(), vecA.ptr(), keyStr.ptr(), 0xffffffffu);

    botw::GuestLocal<std::array<u8, 12>> vecB{};
    callVoid(readGuestU32(readU32(actor + 0xe8u) + 0x534u), actor, vecB.ptr());
    keyStr->cstr = 0x1029dc9cu;
    keyStr->vtbl = 0x10263910u;
    callVoid(0x030ec7dcu, buf.ptr(), vecB.ptr(), keyStr.ptr(), 0xffffffffu);

    callVoid(0x037b8284u, owner, guestPtr(0x1029dc94u), buf.ptr());
    callVoid(0x0420cd64u, buf.ptr(), 0x20u, 0x34u, 0x0327a24cu, 0u, 0u);
}

u32 loadDualArchive034f5478(u8* owner) {
    if (callU32(0x034f546cu, owner) == 0u) {
        return readU8(owner + 0x01u) & 1u;
    }
    if ((readU8(owner + 0x01u) & 1u) == 1u) {
        return 1u;
    }
    if (callU32(0x037d8324u, readPtr(readPtr(owner + 0x20u))) == 0u) {
        return readU8(owner + 0x01u) & 1u;
    }

    u8* slotCheck = readPtr(owner + 0x20u);
    if (readU32(owner + 0x1cu) > 1u) {
        slotCheck += 4u;
    }
    if (callU32(0x037d8324u, readPtr(slotCheck)) == 0u) {
        return readU8(owner + 0x01u) & 1u;
    }

    botw::GuestLocal<std::array<u8, 104>> req{};
    botw::GuestLocal<GuestSafeString> pathStr;
    botw::GuestLocal<GuestSafeString> modeStr;

    auto submitSlot = [&](u8* targetHandle, u32 strAAddr, u32 strBAddr) {
        initArchiveRequestBase(req->data(), 1u, 0u, 2u, readU32(owner + 0x28u),
                               toGuestAddr(owner + 0x114u), toGuestAddr(owner + 0x144u), 0u);
        pathStr->cstr = strAAddr;
        pathStr->vtbl = 0x10263910u;
        callVoid(0x030b0cb8u, req->data() + 0x60u, pathStr.ptr());
        modeStr->cstr = strBAddr;
        modeStr->vtbl = 0x10263910u;
        callVoid(0x030b0cb8u, req->data() + 0x1cu, modeStr.ptr());
        callVoid(0x037d8690u, targetHandle, req.ptr());
    };

    submitSlot(readPtr(readPtr(owner + 0x20u)), 0x102d0668u, 0x102d0650u);

    u8* slot2 = readPtr(owner + 0x20u);
    if (readU32(owner + 0x1cu) > 1u) {
        slot2 += 4u;
    }
    submitSlot(readPtr(slot2), 0x102d0688u, 0x102d0650u);

    writeU8(owner + 0x01u, static_cast<u8>(readU8(owner + 0x01u) | 1u));
    return 1u;
}

u32 initComputeBuffer035c97a0(u8* owner, u8* argA, u8* argB) {
    if (readPtr(owner + 0x260u) != nullptr) {
        return 0u;
    }

    u8* mgr0 = readGuestPtr(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
    u8* target0 = callPtr(readGuestU32(readU32(mgr0 + 0x0cu) + 0x14u), mgr0 + 0x08u, 0u);
    u8* tex0 = target0 + 0xa8u;

    u8* mgr1 = readGuestPtr(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
    u8* target1 = callPtr(readGuestU32(readU32(mgr1 + 0x0cu) + 0x14u), mgr1 + 0x08u, 1u);
    u8* tex1 = target1 + 0xa8u;

    const u32 base0 = readU32(target0 + 0xb4u) + readU32(target0 + 0xb8u);
    const u32 base1 = readU32(target1 + 0xb4u) + readU32(target1 + 0xb8u);
    if (base0 == 0u || base1 == 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> str;
    str->cstr = 0x102ead2cu;
    str->vtbl = 0x10263910u;
    u8* bufObj = callPtr(0x035d2c40u, str.ptr(), argA, argB);
    if (bufObj == nullptr) {
        return 0u;
    }

    const u32 v0 = callU32(0x03a7e48cu, tex0);
    u32 width = readU32(tex0 + 0x24u);
    if (static_cast<s32>(width) < static_cast<s32>(v0)) {
        width = v0;
    }

    u32 pow2 = width | (width >> 1);
    pow2 = pow2 | (pow2 >> 2);
    pow2 = pow2 | (pow2 >> 4);
    pow2 = (pow2 | (pow2 >> 8)) + 1u;
    const u32 pad = pow2 - width;

    const u32 q0 = callU32(0x03a7e790u, tex0, 1u) / pow2;
    callVoid(0x035d2d24u, bufObj, guestPtr(base0 + q0 * width), pad * q0);

    const u32 s1a = callU32(0x03a7e790u, tex0, 1u);
    const u32 q1 = callU32(0x03a7e790u, tex0, 2u) / pow2;
    callVoid(0x035d2d24u, bufObj, guestPtr(base0 + s1a + q1 * width), pad * q1);

    const u32 s2a = callU32(0x03a7e790u, tex0, 1u);
    const u32 s2b = callU32(0x03a7e790u, tex0, 2u);
    const u32 q2 = callU32(0x03a7e790u, tex0, 3u) / pow2;
    callVoid(0x035d2d24u, bufObj, guestPtr(base0 + s2a + s2b + q2 * width), pad * q2);

    const u32 q3 = callU32(0x03a7e790u, tex1, 1u) / pow2;
    callVoid(0x035d2d24u, bufObj, guestPtr(base1 + q3 * width), pad * q3);

    const u32 s4a = callU32(0x03a7e790u, tex1, 1u);
    const u32 q4 = callU32(0x03a7e790u, tex1, 2u) / pow2;
    callVoid(0x035d2d24u, bufObj, guestPtr(base1 + s4a + q4 * width), pad * q4);

    writePtr(owner + 0x260u, bufObj);
    return 1u;
}

void calcGridCellPos034cd044(u8* grid, u8* outPos, u8* cellCoords, u32 cornerMode) {
    const s32 cellX = readS32(cellCoords + 0x00u);
    const s32 cellZ = readS32(cellCoords + 0x04u);
    const s32 stepX = readS32(grid + 0x13cu);
    const s32 stepZ = readS32(grid + 0x140u);
    const s32 origX = readS32(grid + 0x134u);
    const s32 origZ = readS32(grid + 0x138u);

    s32 gx = cellX * stepX + origX;
    s32 gz = cellZ * stepZ + origZ;

    if (cornerMode == 1u) {
        gz += stepZ;
    } else if (cornerMode == 2u) {
        gx += stepX;
    } else if (cornerMode == 3u) {
        gx += stepX;
        gz += stepZ;
    } else if (cornerMode == 4u) {
        gx += stepX / 2;
        gz += stepZ / 2;
    }

    writeF32(outPos + 0x00u, static_cast<f32>(gx));
    writeF32(outPos + 0x04u, readGuestF32(0x102ccf90u));
    writeF32(outPos + 0x08u, static_cast<f32>(gz));
}

void dtor03782070(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x1031936cu);
    writeU32(self + 0x04u, 0x103193bcu);
    writeU32(self + 0x08u, 0x10319354u);

    u8* sub = readPtr(self + 0x13560u);
    if (sub != nullptr) {
        callVoid(0x030bb614u, sub + 0x320u, 2u);
        callVoid(0x030bb614u, sub + 0x2acu, 2u);
        callVoid(0x030bb614u, sub + 0x238u, 2u);
        callVoid(0x030bb614u, sub + 0x1c4u, 2u);
        callVoid(0x0308e6d0u, sub);
    }

    callVoid(0x030bb614u, self + 0x1ff98u, 2u);
    callVoid(0x030bb614u, self + 0x1fe7cu, 2u);
    callVoid(0x0420cd64u, self + 0x1d07cu, 0x80u, 0x5cu, 0x03788a78u, 0u, 0u);

    if (static_cast<u32>(toGuestAddr(self) + 0x13a78u) != 0u) {
        callVoid(0x030bb614u, self + 0x1cf40u, 2u);
        callVoid(0x030bb614u, self + 0x1cf04u, 2u);
        callVoid(0x030bb614u, self + 0x1cec8u, 2u);
        callVoid(0x030bb614u, self + 0x1ce8cu, 2u);
        callVoid(0x0420cd64u, self + 0x13a8cu, 0x100u, 0x94u, 0x03788ddcu, 0u, 0u);
    }

    callVoid(0x030bb614u, self + 0x13a10u, 2u);

    if (static_cast<u32>(toGuestAddr(self) + 0x758cu) != 0u) {
        callVoid(0x0420cd64u, self + 0x7608u, 0x40u, 0x2fcu, 0x03788bc0u, 0u, 0u);
        callVoid(0x030bb614u, self + 0x75ccu, 2u);
        callVoid(0x030bb614u, self + 0x7590u, 2u);
    }

    callVoid(0x030bb614u, self + 0x7550u, 2u);
    callVoid(0x0367117cu, self + 0x6f0cu, 2u);
    callVoid(0x037ddac4u, self + 0x6ed8u, 2u);
    callVoid(0x037ddac4u, self + 0x6e98u, 2u);
    callVoid(0x037ddac4u, self + 0x6e68u, 2u);
    callVoid(0x0420cd64u, self + 0x6c88u, 10u, 0x30u, 0x037ddac4u, 0u, 0u);
    callVoid(0x030bb614u, self + 0x6c38u, 2u);

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void loadActorConfig031e8ebc(u8* owner) {
    botw::GuestLocal<std::array<u8, 80>> pathStr{};
    initFixedSafeString(pathStr->data(), 0x40u, 0x102941c8u);

    u8* target = readPtr(owner + 0x00u);
    u32 found = 0u;
    if (target == nullptr) {
        u8* fallback = readPtr(owner + 0x04u);
        if (fallback == nullptr) {
            return;
        }
        callVoid(readGuestU32(readU32(fallback + 0x10u) + 0x1cu), fallback + 0x0cu);
        callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x102945dcu), readPtr(fallback + 0x0cu));
        found = callU32(0x037efcd8u, readGuestPtr(0x1047c3c8u), pathStr.ptr(), 0u);
    } else {
        callVoid(readGuestU32(readU32(target + 0x18u) + 0x1cu), target + 0x14u);
        callVoid(0x030b0e10u, pathStr.ptr(), guestPtr(0x102945dcu), readPtr(target + 0x14u));
        found = callU32(0x037efcd8u, readGuestPtr(0x1047c3c8u), pathStr.ptr(), 0u);
    }

    if (found == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 88>> req{};
    u8* r = req->data();
    writeU8(r + 0x00u, 1u);
    writeU8(r + 0x01u, 1u);
    writeU32(r + 0x04u, 0u);
    callVoid(0x037e5bfcu, r + 0x08u);

    writeU8(r + 0x01u, 1u);
    writeU8(r + 0x00u, 1u);

    botw::GuestLocal<GuestSafeString> extStr;
    extStr->cstr = 0x102945f0u;
    extStr->vtbl = 0x10263910u;
    callVoid(0x030b0cb8u, r + 0x10u, extStr.ptr());

    writeU8(r + 0x24u, 0u);
    callVoid(0x030b0cb8u, r + 0x50u, pathStr.ptr());
    writeU32(r + 0x28u, 0x100u);
    writeU8(r + 0x22u, 0u);

    u8* mem = callPtr(0x0308e5a0u, 0x120u, readPtr(owner + 0xbcu), 4u);
    u8* resHandle = nullptr;
    if (mem != nullptr) {
        resHandle = callPtr(0x034eeb00u, mem);
    }
    writePtr(owner + 0x100u, resHandle);

    botw::GuestLocal<be<u32>> zeroOut(0u);
    callVoid(0x037eff94u, readGuestPtr(0x1047c3c8u), resHandle, zeroOut.ptr());
    callVoid(0x034eef20u, readPtr(owner + 0x100u), req.ptr());
    writeU32(owner + 0x10cu, readU32(owner + 0x10cu) | 0x4000u);
    callVoid(0x037e5be8u, r + 0x08u, 0u);
}

void updateBoundsAndNotify037d3044(u8* owner, u32 tag, u8* sizeVec, u8* scaleVec) {
    const f32 zero = readGuestF32(0x1031cfb8u);
    const f32 sx = readF32(sizeVec + 0x00u);
    const f32 sy = readF32(sizeVec + 0x04u);

    if (zero < sx) {
        writeF32(owner + 0x38u, sx);
        writeF32(owner + 0x30u, zero);
    } else {
        writeF32(owner + 0x38u, zero);
        writeF32(owner + 0x30u, sx);
    }

    if (zero < sy) {
        writeF32(owner + 0x34u, zero);
        writeF32(owner + 0x3cu, sy);
    } else {
        writeF32(owner + 0x34u, sy);
        writeF32(owner + 0x3cu, zero);
    }

    const f32 half = readGuestF32(0x1031cfbcu);
    const f32 minX = readF32(owner + 0x30u);
    const f32 maxX = readF32(owner + 0x38u);
    const f32 minY = readF32(owner + 0x34u);
    const f32 maxY = readF32(owner + 0x3cu);

    const f32 cx = (minX + maxX) * half;
    const f32 hx = (maxX - minX) * (readF32(scaleVec + 0x00u) * half);
    const f32 cy = (minY + maxY) * half;
    const f32 hy = (maxY - minY) * (readF32(scaleVec + 0x04u) * half);

    writeU32(owner + 0x2cu, tag);
    writeF32(owner + 0x30u, cx - hx);
    writeF32(owner + 0x38u, cx + hx);
    writeF32(owner + 0x34u, cy - hy);
    writeF32(owner + 0x3cu, cy + hy);

    callVoid(0x0308f74cu, owner + 0x50u, owner + 0x30u);
    writePtr(owner + 0x21cu, sizeVec);

    if (readU32(owner + 0x1cu) != 0u) {
        u8* mgr = readPtr(owner + 0x18u);
        u8* obj = callPtr(readGuestU32(readU32(mgr) + 0x14u), mgr);
        writePtr(owner + 0x20u, obj);
        callVoid(readGuestU32(readU32(obj) + 0x1cu), obj);
        writeU32(owner + 0x1cu, 0u);
    }

    u8* notifier = callPtr(0x037d97e4u);
    if (notifier != nullptr) {
        callVoid(0x030be68cu, owner + 0x7cu, notifier, 1u);
    }
}

BOTW_EXPORT(0x039b19e4, &setupEffectPass039b19e4);
BOTW_EXPORT(0x03274af0, &loadActorModel03274af0);
BOTW_EXPORT(0x035705b0, &drawDebugBox035705b0);
BOTW_EXPORT(0x03640a14, &dtor03640a14);
BOTW_EXPORT(0x03980100, &selectDebugColor03980100);
BOTW_EXPORT(0x03272ef0, &logAIState03272ef0);
BOTW_EXPORT(0x0326fb28, &initTextureTarget0326fb28);
BOTW_EXPORT(0x0358fd38, &playRandomSound0358fd38);
BOTW_EXPORT(0x032f6ecc, &ctor032f6ecc);
BOTW_EXPORT(0x0378cc80, &tryAcquireResourceSlot0378cc80);
BOTW_EXPORT(0x03277c88, &logAIAction03277c88);
BOTW_EXPORT(0x034f5478, &loadDualArchive034f5478);
BOTW_EXPORT(0x035c97a0, &initComputeBuffer035c97a0);
BOTW_EXPORT(0x034cd044, &calcGridCellPos034cd044);
BOTW_EXPORT(0x03782070, &dtor03782070);
BOTW_EXPORT(0x031e8ebc, &loadActorConfig031e8ebc);
BOTW_EXPORT(0x037d3044, &updateBoundsAndNotify037d3044);

} // namespace ksys
