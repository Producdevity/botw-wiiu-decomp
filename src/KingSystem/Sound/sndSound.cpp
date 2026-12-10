// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

void SoundResource::init(sead::Heap* parent_heap, sead::Heap* debug_heap, bool use_large_heap) {
#if BOTW_GUEST_LAYOUT
    const u32 main_size = use_large_heap ? 0x06183000u : 0x02f83000u;
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1031e22cu));
        mSoundHeap = botw::abi::call<sead::Heap*>(kFrameHeapCreate, main_size, name.ptr(),
                                                  parent_heap, 128, 1, 0);
    }

    if (debug_heap) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1031e23cu));
        mDebugHeap = botw::abi::call<sead::Heap*>(kExpHeapCreate, 0x01e00000u, name.ptr(),
                                                  debug_heap, 128, 1, 0);
    }

    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1031e220u));
        mWorkHeap = botw::abi::call<sead::Heap*>(kFrameHeapCreate, 0x0007d000u, name.ptr(),
                                                 parent_heap, 4, 1, 0);
    }

    {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(mSoundHeap.raw() + 0x0cu);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x64u);
        botw::abi::call<void>(fn, mSoundHeap.get());
    }
    {
        const u32 vtbl = *botw::guest_to_host<be<u32>>(mWorkHeap.raw() + 0x0cu);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x6cu);
        botw::abi::call<void>(fn, mWorkHeap.get());
    }
#else
    (void)parent_heap;
    (void)debug_heap;
    (void)use_large_heap;
#endif
}

BOTW_EXPORT(0x037da80c, &SoundResource::init);

} // namespace ksys::snd
