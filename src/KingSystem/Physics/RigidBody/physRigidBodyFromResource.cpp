// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::phys {

struct RigidBodyInstanceParam {
    BOTW_PAD(0x00, 0x10);
    be<u32> mField10;
    BOTW_PAD(0x14, 0x64);
    be<u32> mNameRaw;
};
BOTW_CHECK_OFFSET(RigidBodyInstanceParam, mField10, 0x10);
BOTW_CHECK_OFFSET(RigidBodyInstanceParam, mNameRaw, 0x78);

class RigidBodyFromResource {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kRigidBodyCtor = 0x0348f18cu;

    static RigidBodyFromResource* construct(RigidBodyFromResource* self,
                                            const RigidBodyInstanceParam* param, u32 motion_type,
                                            sead::Heap* heap, u32 type, f32 scale);

    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
    gptr<const void> mVtable2;
#endif
    BOTW_PAD(0x14, 0x78);
    be<u32> mField8c;
    be<f32> mScale;
    be<f32> mField94;
    be<f32> mField98;
};
BOTW_CHECK_SIZE(RigidBodyFromResource, 0x9c);
BOTW_CHECK_OFFSET(RigidBodyFromResource, mField8c, 0x8c);
BOTW_CHECK_OFFSET(RigidBodyFromResource, mScale, 0x90);

RigidBodyFromResource* RigidBodyFromResource::construct(RigidBodyFromResource* self,
                                                        const RigidBodyInstanceParam* param,
                                                        u32 motion_type, sead::Heap* heap, u32 type,
                                                        f32 scale) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<RigidBodyFromResource*>(kOperatorNew, 0x9cu);
        if (!self)
            return nullptr;
    }
    const u32 masked = static_cast<u32>(param->mNameRaw) & 0xfffffffeu;
    const u32 name_addr = (masked != 0u) ? masked : 0x102ca1b0u;
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    botw::abi::call<void>(kRigidBodyCtor, self, type, motion_type, param, name.ptr(), heap, 1u);
    self->mVtable = gptr<const void>::from_raw(0x102ca1d4u);
    self->mVtable2 = gptr<const void>::from_raw(0x102ca24cu);
    const f32 default_f = *botw::guest_to_host<be<f32>>(0x102ca1acu);
    self->mScale = scale;
    self->mField94 = default_f;
    self->mField8c = param->mField10;
    self->mField98 = default_f;
    return self;
#else
    (void)param;
    (void)motion_type;
    (void)heap;
    (void)type;
    (void)scale;
    return self;
#endif
}

BOTW_EXPORT(0x0349234c, &RigidBodyFromResource::construct);

} // namespace ksys::phys
