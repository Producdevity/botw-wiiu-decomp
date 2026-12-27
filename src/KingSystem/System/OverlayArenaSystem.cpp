// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys {

struct OverlayArena;

struct OverlayArenaInitArg {
    be<u8> flag0;
    be<u8> flag1;
    be<u8> flag2;
    be<u8> flag3;
    be<u8> flag4;
    be<u8> flag5;
    be<u8> flag6;
    BOTW_PAD(0x07, 0x01);
    be<u32> alignment;
    be<u32> size;
    be<f32> float_val;
    gptr<sead::Heap> heap1;
    gptr<sead::Heap> heap2;
    sead::SafeString name;
};
BOTW_CHECK_SIZE(OverlayArenaInitArg, 0x24);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, alignment, 0x08);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, size, 0x0c);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, float_val, 0x10);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, heap1, 0x14);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, heap2, 0x18);
BOTW_CHECK_OFFSET(OverlayArenaInitArg, name, 0x1c);

struct HeapWithVtable {
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

class OverlayArenaSystem {
  public:
    static constexpr u32 kCheckMem = 0x037fbff0u;
    static constexpr u32 kExpHeapTryCreate = 0x030a5e24u;
    static constexpr u32 kOperatorNewHeap = 0x0308e5c8u;
    static constexpr u32 kOverlayArenaCtor = 0x037ddbf0u;
    static constexpr u32 kOverlayArenaInit = 0x037de078u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kGetTerrainMgr = 0x0341d98cu;
    static constexpr u32 kTerrainMgrSetHeap = 0x036aab7cu;
    static constexpr u32 kCreateActorHeap = 0x034ecd3cu;
    static constexpr u32 kCreateOtherArena = 0x034ed27cu;

    void createTexArcWorkHeap();
    void createArena();
    void createTeraSzsWorkArena();
    void createAudioArena();
    void createJpegHeap();
    void createTeraWorkHeap();
    void createPlacementTreeHeap();
    void createHeaps();

  private:
    void createStandardArena(gptr<OverlayArena>& slot, u32 size, u32 name_addr) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kCheckMem);
        if (slot)
            return;
        sead::Heap* parent = mHeap;
        if (!parent)
            return;
        auto* arena = botw::abi::call<OverlayArena*>(kOperatorNewHeap, 0xb0u, parent,
                                                     botw::guest_to_host<const void>(0x102cf834u));
        if (arena)
            arena = botw::abi::call<OverlayArena*>(kOverlayArenaCtor, arena);
        slot = arena;
        if (!arena)
            return;

        botw::GuestLocal<OverlayArenaInitArg> arg;
        arg->flag5 = 0;
        arg->heap1 = nullptr;
        arg->flag6 = 1;
        arg->flag3 = 0;
        arg->flag4 = 1;
        arg->flag0 = 1;
        arg->alignment = 4u;
        arg->flag2 = 0;
        arg->heap2 = nullptr;
        arg->name = sead::SafeString::fromGuestAddr(0x10263a00u);
        arg->float_val = *botw::guest_to_host<be<f32>>(0x102cf8b8u);
        arg->size = size;
        arg->flag1 = 1;

        botw::GuestLocal<sead::SafeString> name_str(sead::SafeString::fromGuestAddr(name_addr));
        botw::abi::call<void>(kSafeStringAssign, &arg->name, name_str.ptr());

        arg->flag4 = 0;
        arg->flag6 = 0;
        arg->heap2 = nullptr;
        arg->heap1 = mHeap;
        if (botw::abi::call<bool>(kOverlayArenaInit, static_cast<OverlayArena*>(slot), arg.ptr()))
            botw::abi::call<void>(kCheckMem);
#else
        (void)slot;
        (void)size;
        (void)name_addr;
#endif
    }

  public:
    BOTW_PAD(0x00, 0x18);
    gptr<sead::Heap> mHeap;
    BOTW_PAD(0x1c, 0x04);
    gptr<sead::Heap> mHeap2;
    BOTW_PAD(0x24, 0x04);
    gptr<sead::Heap> mPlacementTreeHeap;
    gptr<sead::Heap> mTeraWorkHeap;
    BOTW_PAD(0x30, 0x0c);
    gptr<sead::Heap> mTexArcWorkHeap;
    gptr<OverlayArena> mArena;
    gptr<OverlayArena> mTeraSzsWorkArena;
    gptr<OverlayArena> mAudioArena;
    BOTW_PAD(0x4c, 0x04);
    gptr<sead::Heap> mJpegHeap;
};
BOTW_CHECK_OFFSET(OverlayArenaSystem, mHeap, 0x18);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mHeap2, 0x20);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mPlacementTreeHeap, 0x28);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mTeraWorkHeap, 0x2c);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mTexArcWorkHeap, 0x3c);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mArena, 0x40);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mTeraSzsWorkArena, 0x44);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mAudioArena, 0x48);
BOTW_CHECK_OFFSET(OverlayArenaSystem, mJpegHeap, 0x50);

void OverlayArenaSystem::createTexArcWorkHeap() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    if (mTexArcWorkHeap)
        return;
    sead::Heap* parent = mHeap;
    if (!parent)
        return;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cf8acu));
    auto* heap = botw::abi::call<sead::Heap*>(kExpHeapTryCreate, 0x02000000u, name.ptr(), parent,
                                              4u, 1u, 1u);
    mTexArcWorkHeap = heap;
    if (heap)
        botw::abi::call<void>(kCheckMem);
#endif
}

void OverlayArenaSystem::createArena() { createStandardArena(mArena, 0x02cfff40u, 0x102cf8bcu); }

void OverlayArenaSystem::createTeraSzsWorkArena() {
    createStandardArena(mTeraSzsWorkArena, 0x003fff40u, 0x102cf8ccu);
}

void OverlayArenaSystem::createAudioArena() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    if (mAudioArena)
        return;
    sead::Heap* parent = mHeap;
    if (!parent)
        return;
    auto* arena = botw::abi::call<OverlayArena*>(kOperatorNewHeap, 0xb0u, parent,
                                                 botw::guest_to_host<const void>(0x102cf834u));
    if (arena)
        arena = botw::abi::call<OverlayArena*>(kOverlayArenaCtor, arena);
    mAudioArena = arena;
    if (!arena)
        return;

    botw::GuestLocal<OverlayArenaInitArg> arg;
    arg->flag0 = 0;
    arg->flag6 = 1;
    arg->flag4 = 1;
    arg->heap2 = nullptr;
    arg->name = sead::SafeString::fromGuestAddr(0x10263a00u);
    arg->alignment = 4u;
    arg->size = 0x01a00000u;
    arg->heap1 = nullptr;
    arg->float_val = *botw::guest_to_host<be<f32>>(0x102cf8b8u);
    arg->flag3 = 0;
    arg->flag1 = 1;
    arg->flag5 = 0;
    arg->flag2 = 0;

    botw::GuestLocal<sead::SafeString> name_str(sead::SafeString::fromGuestAddr(0x102cf8d8u));
    botw::abi::call<void>(kSafeStringAssign, &arg->name, name_str.ptr());

    u8* sys = botw::global_at<gptr<u8>, 0x1047c388u>();
    arg->heap1 = mHeap;
    arg->heap2 = *reinterpret_cast<gptr<sead::Heap>*>(sys + 0x18);
    arg->alignment = 128u;
    if (botw::abi::call<bool>(kOverlayArenaInit, static_cast<OverlayArena*>(mAudioArena),
                              arg.ptr()))
        botw::abi::call<void>(kCheckMem);
#endif
}

void OverlayArenaSystem::createJpegHeap() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    if (mJpegHeap)
        return;
    sead::Heap* parent = mHeap;
    if (!parent)
        return;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cf8fcu));
    auto* heap = botw::abi::call<sead::Heap*>(kExpHeapTryCreate, 0x00900000u, name.ptr(), parent,
                                              4u, 1u, 1u);
    mJpegHeap = heap;
    if (heap)
        botw::abi::call<void>(kCheckMem);
#endif
}

void OverlayArenaSystem::createTeraWorkHeap() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    if (botw::abi::call<void*>(kGetTerrainMgr)) {
        if (mTeraWorkHeap)
            return;
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cf904u));
        auto* heap = botw::abi::call<sead::Heap*>(kExpHeapTryCreate, 0u, name.ptr(),
                                                  static_cast<sead::Heap*>(mHeap), 4u, 1u, 0u);
        mTeraWorkHeap = heap;
        if (!heap)
            return;
        void* mgr = botw::abi::call<void*>(kGetTerrainMgr);
        botw::abi::call<void>(kTerrainMgrSetHeap, mgr, static_cast<sead::Heap*>(mTeraWorkHeap));
        auto* h = reinterpret_cast<HeapWithVtable*>(static_cast<sead::Heap*>(mTeraWorkHeap));
        const u32 adjust_fn = *botw::guest_to_host<be<u32>>(h->mVtable.raw() + 0x2cu);
        botw::abi::call<void>(adjust_fn, h);
    }
    botw::abi::call<void>(kCheckMem);
#endif
}

void OverlayArenaSystem::createPlacementTreeHeap() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    if (mPlacementTreeHeap)
        return;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cf910u));
    mPlacementTreeHeap = botw::abi::call<sead::Heap*>(kExpHeapTryCreate, 0x00400000u, name.ptr(),
                                                      static_cast<sead::Heap*>(mHeap), 4u, 1u, 0u);
    botw::abi::call<void>(kCheckMem);
#endif
}

void OverlayArenaSystem::createHeaps() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCheckMem);
    botw::abi::call<void>(kCheckMem);
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x102cf920u));
    auto* heap = botw::abi::call<sead::Heap*>(kExpHeapTryCreate, 0x00400000u, name.ptr(),
                                              static_cast<sead::Heap*>(mHeap), 4u, 1u, 1u);
    mHeap2 = heap;
    if (!heap)
        return;
    botw::abi::call<void>(kCheckMem);
    botw::abi::call<void>(kCreateActorHeap, this);
    createTexArcWorkHeap();
    createArena();
    createTeraSzsWorkArena();
    createAudioArena();
    botw::abi::call<void>(kCreateOtherArena, this);
    createJpegHeap();
    botw::abi::call<void>(0x034ed408u, this);
    createPlacementTreeHeap();
    botw::abi::call<void>(kCheckMem);
#endif
}

BOTW_EXPORT(0x034ece8c, &OverlayArenaSystem::createTexArcWorkHeap);
BOTW_EXPORT(0x034ecf10, &OverlayArenaSystem::createArena);
BOTW_EXPORT(0x034ed034, &OverlayArenaSystem::createTeraSzsWorkArena);
BOTW_EXPORT(0x034ed158, &OverlayArenaSystem::createAudioArena);
BOTW_EXPORT(0x034ed384, &OverlayArenaSystem::createJpegHeap);
BOTW_EXPORT(0x034ed408, &OverlayArenaSystem::createTeraWorkHeap);
BOTW_EXPORT(0x034ed4b0, &OverlayArenaSystem::createPlacementTreeHeap);
BOTW_EXPORT(0x034ed524, &OverlayArenaSystem::createHeaps);

} // namespace ksys
