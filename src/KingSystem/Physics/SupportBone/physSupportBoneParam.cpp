// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace ksys::phys {

struct SafeStringParam {
    BOTW_PAD(0x00, 0x08);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    sead::SafeString mValue;
};
BOTW_CHECK_SIZE(SafeStringParam, 0x14);
BOTW_CHECK_OFFSET(SafeStringParam, mValue, 0x0c);

class SupportBoneParam : public agl::utl::IParameterObj {
  public:
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;

    static SupportBoneParam* construct(SupportBoneParam* self);

    gptr<const void> mExtraVtable;
    SafeStringParam mFileName;
};
BOTW_CHECK_SIZE(SupportBoneParam, 0x34);
BOTW_CHECK_OFFSET(SupportBoneParam, mExtraVtable, 0x1c);
BOTW_CHECK_OFFSET(SupportBoneParam, mFileName, 0x20);

SupportBoneParam* SupportBoneParam::construct(SupportBoneParam* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SupportBoneParam*>(agl::utl::kOperatorNew, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, self);
    self->mVtable = gptr<const void>::from_raw(0x10322588u);
    self->mExtraVtable = gptr<const void>::from_raw(0x103225d0u);

    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322568u));
    botw::GuestLocal<sead::SafeString> label(sead::SafeString::fromGuestAddr(0x10322538u));
    SafeStringParam* param = &self->mFileName;
    botw::abi::call<void>(agl::utl::kParameterBaseCtor, param);
    param->mVtable = gptr<const void>::from_raw(0x103224a8u);
    param->mValue = sead::SafeString::fromGuestAddr(0x10263a00u);
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x10322484u));
    botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, param, name.ptr(), label.ptr(),
                          meta.ptr(), self);
    botw::abi::call<void>(kSafeStringAssign, &param->mValue,
                          botw::guest_to_host<const sead::SafeString>(0x10549fecu));
    return self;
#else
    return self;
#endif
}

BOTW_EXPORT(0x0381b63c, &SupportBoneParam::construct);

} // namespace ksys::phys
