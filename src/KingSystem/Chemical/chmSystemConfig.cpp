// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace ksys::chm {

class SystemConfig {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kParamIoCtor = 0x03ad3140u;
    static constexpr u32 kSubObjACtor = 0x0386e334u;
    static constexpr u32 kSubObjBCtor = 0x0386d2b4u;
    static constexpr u32 kSubObjCCtor = 0x031a08b8u;
    static constexpr u32 kVecNew = 0x0420cbd8u;

    static SystemConfig* construct(SystemConfig* self);

    BOTW_PAD(0x000, 0x020);
    be<u32> mVtable20;
    BOTW_PAD(0x024, 0x168);
    be<u32> mVtable18c;
    BOTW_PAD(0x190, 0x010);
    sead::Buffer<u8> mBuf0;
    sead::Buffer<u8> mBuf1;
    sead::Buffer<u8> mBuf2;
    u8 mSubObjA[0x4a8];
    u8 mSubObjB[0x240];
    u8 mSubObjC[0x2e0];
    u8 mSubArray[3 * 0x28];
};
BOTW_CHECK_SIZE(SystemConfig, 0xbf8);
BOTW_CHECK_OFFSET(SystemConfig, mVtable20, 0x020);
BOTW_CHECK_OFFSET(SystemConfig, mVtable18c, 0x18c);
BOTW_CHECK_OFFSET(SystemConfig, mBuf0, 0x1a0);
BOTW_CHECK_OFFSET(SystemConfig, mSubObjA, 0x1b8);
BOTW_CHECK_OFFSET(SystemConfig, mSubObjB, 0x660);
BOTW_CHECK_OFFSET(SystemConfig, mSubObjC, 0x8a0);
BOTW_CHECK_OFFSET(SystemConfig, mSubArray, 0xb80);

SystemConfig* SystemConfig::construct(SystemConfig* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SystemConfig*>(kOperatorNew, 0xbf8u);
        if (!self)
            return nullptr;
    }
    {
        botw::GuestLocal<sead::SafeString> io_name(sead::SafeString::fromGuestAddr(0x1028c888u));
        botw::abi::call<void>(kParamIoCtor, self, io_name.ptr(), 0u);
    }
    self->mVtable20 = 0x1028c8c0u;
    self->mVtable18c = 0x1028c928u;
    self->mBuf0.mSize = 0;
    self->mBuf0.mBuffer = nullptr;
    self->mBuf1.mSize = 0;
    self->mBuf1.mBuffer = nullptr;
    self->mBuf2.mSize = 0;
    self->mBuf2.mBuffer = nullptr;
    botw::abi::call<void>(kSubObjACtor, self->mSubObjA);
    botw::abi::call<void>(kSubObjBCtor, self->mSubObjB);
    botw::abi::call<void>(kSubObjCCtor, self->mSubObjC);
    botw::abi::call<void>(kVecNew, self->mSubArray, 3, 40, 0x031a0838u);
    return self;
#else
    return self;
#endif
}

BOTW_EXPORT(0x0319fa00, &SystemConfig::construct);

} // namespace ksys::chm
