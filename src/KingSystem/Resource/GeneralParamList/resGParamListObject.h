// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <new>

#include "utility/aglParameter.h"

namespace ksys::res {

class GParamListObject {
  public:
    static constexpr u32 kBaseVtable = 0x1030e3ccu;

    GParamListObject() {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(kBaseVtable);
#endif
    }

    agl::utl::ParameterObj& getObj() { return mObj; }

#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    agl::utl::ParameterObj mObj;
};
BOTW_CHECK_SIZE(GParamListObject, 0x20);

template <typename T, u32 VtableAddr> T* constructGParamListObject(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T();
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

} // namespace ksys::res
