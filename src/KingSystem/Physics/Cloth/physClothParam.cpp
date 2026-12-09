// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Cloth/physClothParam.h"

namespace ksys::phys {

namespace {

template <typename T, u32 VtableAddr> T* constructPhysParamObj(T* self) {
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

ClothSubWindParam::ClothSubWindParam()
    : sub_wind_direction(sead::Vector3f::ey(), "sub_wind_direction", "", "", this,
                         kClothParamVec3Vtable),
      sub_wind_frequency(0.2f, "sub_wind_frequency", "", "", this, kClothParamF32Vtable),
      sub_wind_speed(0.0f, "sub_wind_speed", "", "", this, kClothParamF32Vtable) {}

ClothParam::ClothParam()
    : wind_drag(5.0f, "wind_drag", "", "", this, kClothParamF32Vtable),
      wind_frequency(5.0f, "wind_frequency", "", "", this, kClothParamF32Vtable),
      wind_min_speed(-4.0f, "wind_min_speed", "", "", this, kClothParamF32Vtable),
      wind_max_speed(10.0f, "wind_max_speed", "", "", this, kClothParamF32Vtable),
      sub_wind_factor_main(1.0f, "sub_wind_factor_main", "", "", this, kClothParamF32Vtable),
      sub_wind_factor_add(0.0f, "sub_wind_factor_add", "", "", this, kClothParamF32Vtable),
      wind_enable(true, "wind_enable", "", "", this, kClothParamBoolVtable),
      writeback_to_local(false, "writeback_to_local", "", "", this, kClothParamBoolVtable),
      name("", "name", "", "", this, kClothParamStrVtable),
      base_bone("Root", "base_bone", "", "", this, kClothParamStrVtable) {
#if BOTW_GUEST_LAYOUT
    name.mValue.mStringTop = botw::guest_to_host<sead::SafeString>(0x10549fecu)->mStringTop;
    base_bone.mValue.mStringTop = botw::guest_to_host<const char>(0x103217e8u);
#endif
}

BOTW_EXPORT(0x03809d9c, &constructPhysParamObj<ClothParam, 0x10321784u>);
BOTW_EXPORT(0x0380a234, &constructPhysParamObj<ClothSubWindParam, 0x1032173cu>);

} // namespace ksys::phys
