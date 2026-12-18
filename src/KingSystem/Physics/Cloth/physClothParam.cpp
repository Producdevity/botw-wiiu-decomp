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
      sub_wind_speed(0.0f, "sub_wind_speed", "", "", this, kClothParamF32Vtable) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(0x1032173cu);
#endif
}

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

namespace {

s32 assignEmptySetupPath(agl::utl::Parameter<sead::SafeString>* param) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030b0cb8u, &param->mValue,
                          botw::guest_to_host<sead::SafeString>(0x10549fecu));
#else
    (void)param;
#endif
    return 0;
}

} // namespace

ClothHeaderParam::ClothHeaderParam()
    : cloth_setup_file_path("", "cloth_setup_file_path",
                            "Cloth\xE3\x82\xBB\xE3\x83\x83\xE3\x83\x88\xE3\x82\xA2\xE3\x83\x83\xE3"
                            "\x83\x97\xE3\x83\x95\xE3\x82\xA1\xE3\x82\xA4\xE3\x83\xAB(.hkt)",
                            "", this, kClothParamStrVtable),
      cloth_num(assignEmptySetupPath(&cloth_setup_file_path), "cloth_num", "cloth_num", "", this,
                kClothParamS32Vtable),
      cloth_setup_file_path_str(sead::SafeString::NoInitTag{}) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(0x103216f4u);
    cloth_setup_file_path_str.mStringTop = cloth_setup_file_path_str.mBuffer;
    cloth_setup_file_path_str.mBufferSize = 64;
    cloth_setup_file_path_str.mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, &cloth_setup_file_path_str);
    cloth_setup_file_path_str.mVtable = gptr<const void>::from_raw(0x10321384u);
    cloth_setup_file_path_str.mBuffer[0] = *botw::guest_to_host<char>(0x10263a00u);
    cloth_setup_file_path_str.mVtable = gptr<const void>::from_raw(0x103213b4u);
#else
    cloth_setup_file_path_str.mStringTop = cloth_setup_file_path_str.mBuffer;
    cloth_setup_file_path_str.mBufferSize = 64;
    cloth_setup_file_path_str.mBuffer[0] = '\0';
#endif
}

ClothSetParam::ClothSetParam() : header(), sub_wind(), params{} {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(0x10321938u);
#endif
    params.mSize = 0;
    params.mBuffer = nullptr;
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("ClothHeader"));
        botw::abi::call<void>(agl::utl::kIParameterListAddObj, this, &header, name.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("ClothSubWind"));
        botw::abi::call<void>(agl::utl::kIParameterListAddObj, this, &sub_wind, name.ptr());
    }
#endif
}

BOTW_EXPORT(0x03809d9c, &constructPhysParamObj<ClothParam, 0x10321784u>);
BOTW_EXPORT(0x0380a234, &constructPhysParamObj<ClothSubWindParam, 0x1032173cu>);
BOTW_EXPORT(0x0380a3e0, &constructPhysParamObj<ClothSetParam, 0x10321938u>);

} // namespace ksys::phys
