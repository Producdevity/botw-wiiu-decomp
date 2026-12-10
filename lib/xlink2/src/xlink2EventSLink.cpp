// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "container/seadPtrArray.h"

namespace xlink2 {

struct SLinkOffsetList {
    gptr<u8> mPrev;
    gptr<u8> mNext;
    be<s32> mCount;
    be<s32> mOffset;
};
BOTW_CHECK_SIZE(SLinkOffsetList, 0x10);

struct AssetExecutorSLink {
    BOTW_PAD(0x00, 0x24);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    BOTW_PAD(0x28, 0x0c);
    u8 mSoundHandle;
};
BOTW_CHECK_OFFSET(AssetExecutorSLink, mSoundHandle, 0x34);

class EventSLink {
  public:
    static constexpr u32 kSystemAddError = 0x03b9cb08u;
    static constexpr u32 kBufferFullFmtAddr = 0x103c5e1cu;

    u32 getSoundHandle(sead::PtrArrayImpl* out_handles) const;

    BOTW_PAD(0x00, 0x10);
    gptr<u8> mpUserInstance;
    BOTW_PAD(0x14, 0x14);
    SLinkOffsetList mAliveAssetExecutors;
};
BOTW_CHECK_OFFSET(EventSLink, mpUserInstance, 0x10);
BOTW_CHECK_OFFSET(EventSLink, mAliveAssetExecutors, 0x28);

u32 EventSLink::getSoundHandle(sead::PtrArrayImpl* out_handles) const {
    u32 count = 0;
    const s32 offset = mAliveAssetExecutors.mOffset;
    const u8* sentinel = reinterpret_cast<const u8*>(&mAliveAssetExecutors) - offset;
    const u8* cur = static_cast<const u8*>(mAliveAssetExecutors.mNext) - offset;

    while (cur != sentinel) {
        if (static_cast<s32>(out_handles->mPtrNum) >= static_cast<s32>(out_handles->mPtrNumMax)) {
#if BOTW_GUEST_LAYOUT
            void* system = botw::global_at<gptr<void>, 0x1047f028u>();
            void* user = *reinterpret_cast<gptr<void>*>(static_cast<u8*>(mpUserInstance) + 0x18);
            botw::abi::call<void>(kSystemAddError, system, 28u, user,
                                  botw::guest_to_host<const char>(kBufferFullFmtAddr));
#endif
            break;
        }
#if BOTW_GUEST_LAYOUT
        const auto* exec = reinterpret_cast<const AssetExecutorSLink*>(cur);
        const u32 fn = *botw::guest_to_host<be<u32>>(exec->mVtable.raw() + 0x1cu);
        if (botw::abi::call<bool>(fn, exec)) {
            if (static_cast<s32>(out_handles->mPtrNum) <
                static_cast<s32>(out_handles->mPtrNumMax)) {
                out_handles->mPtrs[static_cast<s32>(out_handles->mPtrNum)] =
                    const_cast<u8*>(&exec->mSoundHandle);
                out_handles->mPtrNum = static_cast<s32>(out_handles->mPtrNum) + 1;
            }
            ++count;
        }
#endif
        const u8* next_node = *reinterpret_cast<const gptr<u8>*>(cur + offset + 4);
        cur = next_node - offset;
    }
    return count;
}

BOTW_EXPORT(0x03b8f250, &EventSLink::getSoundHandle);

} // namespace xlink2
