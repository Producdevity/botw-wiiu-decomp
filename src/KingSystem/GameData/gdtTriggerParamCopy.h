// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"

namespace ksys::gdt {

struct FlagCopyRecord {
    u8 bit_flags;
    u8 pad_01;
    be<s16> sub_index;
    be<u32> name_hash;
};
BOTW_CHECK_SIZE(FlagCopyRecord, 0x08);

struct FlagBase {
    gptr<const void> mVtable;

    u32 getHashVirtual() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x14u);
        return botw::abi::call<u32>(fn, this);
#else
        return 0;
#endif
    }

    const void* getPropertiesVirtual() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x34u);
        return botw::abi::call<const void*>(fn, this);
#else
        return nullptr;
#endif
    }

    void resetToInitialValueVirtual() {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x44u);
        botw::abi::call<void>(fn, this);
#endif
    }

    s32 getCategoryVirtual() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
        return botw::abi::call<s32>(fn, this);
#else
        return 0;
#endif
    }
};

template <typename T> struct FlagPtrArray {
    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<T>> mPtrs;

    s32 size() const { return mPtrNum; }

    T* at(s32 idx) const {
        if (static_cast<u32>(idx) >= static_cast<u32>(static_cast<s32>(mPtrNum)))
            return nullptr;
        return mPtrs[idx];
    }
};
BOTW_CHECK_SIZE(FlagPtrArray<FlagBase>, 0x0c);

struct FlagCopyObjArray {
    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<FlagCopyRecord>> mPtrs;
    gptr<FlagCopyRecord> mFreeList;

    FlagCopyRecord* at(s32 idx) const {
        if (static_cast<u32>(idx) >= static_cast<u32>(static_cast<s32>(mPtrNum)))
            return nullptr;
        return mPtrs[idx];
    }
};
BOTW_CHECK_SIZE(FlagCopyObjArray, 0x10);

} // namespace ksys::gdt
