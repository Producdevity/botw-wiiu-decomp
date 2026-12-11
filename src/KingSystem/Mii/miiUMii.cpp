// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Mii/miiUMii.h"

namespace ksys::mii {

namespace {

template <u32 Stride> u8* safeArrayAt4(u8* base, u32 idx) {
    if (idx < 4u)
        return base + idx * Stride;
    return base;
}

[[maybe_unused]] void paramInitBool(UMiiParam<bool>* param, const be<u8>* val,
                                    const sead::SafeString* name, const sead::SafeString* label,
                                    agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102c46e4u));
    param->initializeListNode(*name, *label, *meta, obj);
#else
    (void)name;
    (void)label;
    (void)obj;
#endif
    param->mValue = *val;
}

[[maybe_unused]] void paramInitS32(UMiiParam<be<s32>>* param, const be<s32>* val,
                                   const sead::SafeString* name, const sead::SafeString* label,
                                   agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102c46e5u));
    param->initializeListNode(*name, *label, *meta, obj);
#else
    (void)name;
    (void)label;
    (void)obj;
#endif
    param->mValue = *val;
}

[[maybe_unused]] void paramInitF32(UMiiParam<be<f32>>* param, const be<f32>* val,
                                   const sead::SafeString* name, const sead::SafeString* label,
                                   agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102c46e6u));
    param->initializeListNode(*name, *label, *meta, obj);
#else
    (void)name;
    (void)label;
    (void)obj;
#endif
    param->mValue = *val;
}

[[maybe_unused]] void paramInitVec3(UMiiParam<sead::Vector3f>* param, const sead::Vector3f* val,
                                    const sead::SafeString* name, const sead::SafeString* label,
                                    agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102c46e7u));
    param->initializeListNode(*name, *label, *meta, obj);
    param->mValue.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(val->x)));
    param->mValue.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(val->y)));
    param->mValue.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(val->z)));
#else
    (void)name;
    (void)label;
    (void)obj;
    param->mValue = *val;
#endif
}

[[maybe_unused]] void paramInitString(UMiiParam<sead::SafeString>* param,
                                      const sead::SafeString* val, const sead::SafeString* name,
                                      const sead::SafeString* label, agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x102c46e8u));
    param->initializeListNode(*name, *label, *meta, obj);
    botw::abi::call<void>(kSafeStringAssign, &param->mValue, val);
#else
    (void)name;
    (void)label;
    (void)obj;
    param->mValue = *val;
#endif
}

#if BOTW_GUEST_LAYOUT
void assignDummyUser(sead::FixedSafeString<64>& dst) {
    constexpr u32 kOSBlockMove = 0x04004fd0u;
    constexpr u32 kSafeStringVtable = 0x10263910u;

    const u32 dummy_cstr = *botw::guest_to_host<const be<u32>>(0x1046f608u);
    botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(dummy_cstr));
    const u32 assure_fn = *botw::guest_to_host<const be<u32>>(kSafeStringVtable + 0x1cu);
    const u32 dst_top = dst.mStringTop.raw();
    botw::abi::call<void>(assure_fn, src.ptr());
    const u32 src_top = src->mStringTop.raw();
    if (dst_top == src_top)
        return;

    const u32 assure_fn2 = *botw::guest_to_host<const be<u32>>(src->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn2, src.ptr());
    const u8* p = botw::guest_to_host<const u8>(src->mStringTop.raw());
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    s32 len = 0;
    if (p[0] != nul) {
        do {
            ++len;
            ++p;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        } while (*p != nul);
    }
    const s32 cap = static_cast<s32>(dst.mBufferSize);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(kOSBlockMove, dst_top, src_top, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_top + static_cast<u32>(len)) = nul;
}
#endif

} // namespace

void UMii::reset() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    assignDummyUser(mUser);
#endif
    ffsd.no_use_ffsd.mValue = 0u;
    ffsd.type.mValue = 0;

    body.race.mValue = 0;
    body.type.mValue = 0;
    body.number.mValue = 0;
    body.weight.mValue = 1;
    body.height.mValue = 0;

    personal.sex_age.mValue = Personal::SexAge_Man;
    personal.fav_color.mValue = 0;
    personal.sub_color_1.mValue = -1;
    personal.sub_color_2.mValue = -1;
    personal.head_fav_color.mValue = -1;
    personal.shoulder_fav_color.mValue = -1;
    personal.shoulder_sub_color_1.mValue = -1;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSafeStringAssign, &personal.personality.mValue,
                          botw::guest_to_host<const sead::SafeString>(0x10549fecu));
    {
        const u32 voice_cstr = *botw::guest_to_host<const be<u32>>(0x1046f60cu);
        botw::GuestLocal<sead::SafeString> voice(sead::SafeString::fromGuestAddr(voice_cstr));
        botw::abi::call<void>(kSafeStringAssign, &personal.voice_type.mValue, voice.ptr());
    }
#endif

    common.backpack.mValue = -1;
    common.hat.mValue = -1;

    korok.mask.mValue = 0;
    korok.skin_color.mValue = 0;
    korok.left_plant.mValue = 0;
    korok.right_plant.mValue = 0;

    goron.skin_color.mValue = 0;

    gerudo.hair.mValue = 0;
    gerudo.hair_color.mValue = 0;
    gerudo.glass.mValue = 0;
    gerudo.glass_color.mValue = 0;
    gerudo.skin_color.mValue = 0;
    gerudo.lip_color.mValue = 0;

    rito.body_color.mValue = 0;
    rito.hair_color.mValue = -1;

    zora.body_color.mValue = 0;
}

bool UMii::isFemale() const {
    return static_cast<s32>(personal.sex_age.mValue) >= Personal::SexAge_Girl;
}

s32 UMii::getHeightWeightIndex() const {
    return 3 * static_cast<s32>(body.height.mValue) + static_cast<s32>(body.weight.mValue);
}

UMii::Personal::Age UMii::getAge() const {
    const s32 sa = static_cast<s32>(personal.sex_age.mValue);
    if (sa == Personal::SexAge_Boy || sa == Personal::SexAge_Girl)
        return Personal::Age_Child;
    if (sa == Personal::SexAge_Man || sa == Personal::SexAge_Woman)
        return Personal::Age_Adult;
    return Personal::Age_OldAdult;
}

s32 UMii::getBodyTypeIndex() const {
    const auto age = getAge();
    if (age == Personal::Age_Child)
        return 0;
    if (age == Personal::Age_OldAdult)
        return 3;
    if (static_cast<s32>(body.race.mValue) == Body::Race_Gerudo) {
        if (static_cast<u8>(ffsd.no_use_ffsd.mValue) == 1u) {
            if (static_cast<u8>(common.is_mid_age.mValue) != 0u)
                return 1;
        } else {
            if (static_cast<s32>(body.number.mValue) == 1)
                return 1;
        }
    }
    return static_cast<s32>(isFemale()) + 1;
}

s32 UMii::getVoiceTypeIndex() const {
    const auto age = getAge();
    if (age == Personal::Age_Child)
        return 0;
    if (age == Personal::Age_OldAdult)
        return 2;
    return static_cast<s32>(isFemale()) + 1;
}

BOTW_EXPORT(0x0342f5f8, &UMii::reset);
BOTW_EXPORT(0x0342f78c, &UMii::isFemale);
BOTW_EXPORT(0x0342fba0, &UMii::getHeightWeightIndex);
BOTW_EXPORT(0x0342fbb4, &UMii::getAge);
BOTW_EXPORT(0x0342fc14, &UMii::getBodyTypeIndex);
BOTW_EXPORT(0x0342fcc4, &UMii::getVoiceTypeIndex);
BOTW_EXPORT(0x03430104, (&safeArrayAt4<4u>));
BOTW_EXPORT(0x03430310, (&safeArrayAt4<8u>));
BOTW_EXPORT(0x03430324, (&safeArrayAt4<8u>));
BOTW_EXPORT(0x03430d1c, (&safeArrayAt4<16u>));
BOTW_EXPORT(0x034303fc, &paramInitBool);
BOTW_EXPORT(0x03430490, &paramInitS32);
BOTW_EXPORT(0x03430578, &paramInitF32);
BOTW_EXPORT(0x0343060c, &paramInitVec3);
BOTW_EXPORT(0x03430a14, &paramInitString);

} // namespace ksys::mii
