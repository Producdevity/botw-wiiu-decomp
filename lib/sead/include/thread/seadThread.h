// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

class Thread {
  public:
    static constexpr u32 kDefaultPriorityAddr = 0x1027ac80u;

    static s32 getDefaultPriority() { return botw::global_at<be<s32>, kDefaultPriorityAddr>(); }

    s32 getPriority() const {
#if BOTW_GUEST_LAYOUT
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x64u);
        return botw::abi::call<s32>(fn, this);
#else
        return getDefaultPriority();
#endif
    }

    u32 getId() const { return mId; }

  protected:
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    BOTW_PAD(0x10, 0x70);
    be<u32> mId;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(Thread, mId, 0x80); }
};

class ThreadMgr {
  public:
    static constexpr u32 kInstanceAddr = 0x1046c920u;
    // OSGetThreadSpecific.
    static constexpr u32 kGetTlsValue = 0x040050c0u;

    static ThreadMgr* instance() { return botw::global_at<gptr<ThreadMgr>, kInstanceAddr>(); }

    Thread* getCurrentThread() const {
        return botw::abi::call<Thread*>(kGetTlsValue, static_cast<u32>(mThreadPtrTls));
    }

  protected:
    BOTW_PAD(0x00, 0x60);
    be<u32> mThreadPtrTls;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ThreadMgr, mThreadPtrTls, 0x60); }
};

} // namespace sead
