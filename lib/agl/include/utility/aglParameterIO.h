// Adapted from open-ead/agl (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "utility/aglParameterList.h"

namespace agl::utl {

static constexpr u32 kIParameterIOCtor = 0x03ad3140u;
static constexpr u32 kResParameterArchiveCtor = 0x03adf318u;

struct ResParameterArchive {
    gptr<void> mData;
};
BOTW_CHECK_SIZE(ResParameterArchive, 4);

class IParameterIO : public IParameterList {
  public:
    static constexpr u32 kVtable = 0x1036c9d4u;

    IParameterIO() : IParameterList(NoInitTag{}) {}

    void constructIO(const sead::SafeString& name, u32 version) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kIParameterIOCtor, this, &name, version);
#else
        (void)name;
        mpChildObjHead = nullptr;
        mpChildObjTail = nullptr;
        mpChildListHead = nullptr;
        mpChildListTail = nullptr;
        mNameHash = 0u;
        mNext = nullptr;
        mParent = nullptr;
        mName = nullptr;
        mVersion = version;
        mDelegate = nullptr;
        mResFileSize = 0u;
        mFlags = 0u;
#endif
    }

    void applyResParameterArchiveVirtual(const ResParameterArchive& archive) {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x54u);
        botw::abi::call<void>(fn, this, &archive);
#else
        (void)archive;
#endif
    }

    // Each field sits in its own anonymous union so that constructing the object never writes to
    // guest memory: the guest constructors initialize these fields.
    union {
        sead::FixedSafeString<64> mType;
    };
    union {
        be<u32> mVersion;
    };
    union {
        gptr<void> mDelegate;
    };
    union {
        sead::FixedSafeString<256> mPath;
    };
    union {
        be<u32> mResFileSize;
    };
    union {
        be<u32> mFlags;
    };
};
BOTW_CHECK_SIZE(IParameterIO, 0x18c);
BOTW_CHECK_OFFSET(IParameterIO, mType, 0x24);
BOTW_CHECK_OFFSET(IParameterIO, mVersion, 0x70);
BOTW_CHECK_OFFSET(IParameterIO, mDelegate, 0x74);
BOTW_CHECK_OFFSET(IParameterIO, mPath, 0x78);
BOTW_CHECK_OFFSET(IParameterIO, mResFileSize, 0x184);
BOTW_CHECK_OFFSET(IParameterIO, mFlags, 0x188);

} // namespace agl::utl
