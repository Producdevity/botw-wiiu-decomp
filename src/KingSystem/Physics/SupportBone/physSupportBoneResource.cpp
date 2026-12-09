// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/SupportBone/physSupportBoneResource.h"

namespace ksys::phys {

namespace {

template <typename T, u32 VtableAddr> T* constructSupportBoneObj(T* self) {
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

} // namespace

SupportBoneBaseBone::SupportBoneBaseBone()
    : bone(-1, "bone", "bone", "", this, kSupportBoneParamS32Vtable),
      aim(sead::Vector3f::ez(), "aim", "aim", "", this, kSupportBoneParamVec3Vtable),
      up(sead::Vector3f::ey(), "up", "up", "", this, kSupportBoneParamVec3Vtable),
      space(-1, "space", "space", "", this, kSupportBoneParamS32Vtable),
      base_rotate(sead::Quatf::unit(), "base_rotate", "base_rotate", "", this,
                  kSupportBoneParamQuatVtable),
      base_translate(sead::Vector3f::zero(), "base_translate", "base_translate", "", this,
                     kSupportBoneParamVec3Vtable) {}

SupportBoneEntry::SupportBoneEntry()
    : bendH(-1, "bendH", "bendH", "", this, kSupportBoneParamS32Vtable),
      bendV(-1, "bendV", "bendV", "", this, kSupportBoneParamS32Vtable),
      roll(-1, "roll", "roll", "", this, kSupportBoneParamS32Vtable),
      translateX(-1, "translateX", "translateX", "", this, kSupportBoneParamS32Vtable),
      translateY(-1, "translateY", "translateY", "", this, kSupportBoneParamS32Vtable),
      translateZ(-1, "translateZ", "translateZ", "", this, kSupportBoneParamS32Vtable) {}

BOTW_EXPORT(0x0394d0e0, &constructSupportBoneObj<SupportBoneBaseBone, 0x10340414u>);
BOTW_EXPORT(0x0394d700, &constructSupportBoneObj<SupportBoneEntry, 0x10340308u>);

} // namespace ksys::phys
