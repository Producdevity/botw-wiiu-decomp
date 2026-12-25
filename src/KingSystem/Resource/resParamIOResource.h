// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "utility/aglParameterIO.h"

namespace ksys::res {

static constexpr u32 kResourceBaseCtor = 0x037e591cu;
static constexpr u32 kVecCtor = 0x0420cbd8u;

struct ParamIOResourceVtables {
    u32 param_io_vtbl;
    u32 hostio_vtbl;
    u32 path_buf_vtbl;
    u32 path_fixed_vtbl;
    u32 derived_io_vtbl;
    u32 derived_hostio_vtbl;
    u32 derived_res_vtbl;
    u32 derived_res_sub_vtbl;
};

class ParamIOResource : public agl::utl::IParameterIO {
  public:
    ParamIOResource(const char* type, u32 version, const ParamIOResourceVtables& vt)
        : mPath(sead::SafeString::NoInitTag{}) {
        botw::GuestLocal<sead::SafeString> ss_type(botw::guest_rodata_cstr(type));
        constructIO(*ss_type, version);
#if BOTW_GUEST_LAYOUT
        mIdx = 0x1cu;
        mVtable = gptr<const void>::from_raw(vt.param_io_vtbl);
        mHostIONodeVtable = gptr<const void>::from_raw(vt.hostio_vtbl);
        mPath.mStringTop = mPath.mBuffer;
        mPath.mVtable = gptr<const void>::from_raw(0x10263950u);
        mPath.mBufferSize = 128;
        botw::abi::call<void>(0x030b0fbcu, &mPath);
        mPath.mVtable = gptr<const void>::from_raw(vt.path_buf_vtbl);
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        *const_cast<char*>(mPath.cstr()) = static_cast<char>(nul);
        mPath.mVtable = gptr<const void>::from_raw(vt.path_fixed_vtbl);
        botw::abi::call<void>(kResourceBaseCtor, mResourceBase);
        mVtable = gptr<const void>::from_raw(vt.derived_io_vtbl);
        mHostIONodeVtable = gptr<const void>::from_raw(vt.derived_hostio_vtbl);
        mResourceVtables.base = gptr<const void>::from_raw(vt.derived_res_vtbl);
        mResourceVtables.sub = gptr<const void>::from_raw(vt.derived_res_sub_vtbl);
#else
        (void)vt;
        mIdx = 0x1cu;
#endif
    }

    gptr<const void> mHostIONodeVtable;
    be<u32> mIdx;
    sead::FixedSafeString<128> mPath;
    struct ResourceVtables {
        gptr<const void> base;
        BOTW_PAD(0x224, 0x14);
        gptr<const void> sub;
        BOTW_PAD(0x23c, 0x04);
    };
    union {
        ResourceVtables mResourceVtables;
        u8 mResourceBase[0x20];
    };
};
BOTW_CHECK_SIZE(ParamIOResource, 0x240);

template <typename T> T* constructParamIOResource(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T();
    return self;
}

} // namespace ksys::res
