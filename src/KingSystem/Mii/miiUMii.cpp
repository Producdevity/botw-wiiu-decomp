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
    param->mValue.x = val->x;
    param->mValue.y = val->y;
    param->mValue.z = val->z;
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
constexpr u32 kSafeStringDtor = 0x0342fe80u;
constexpr u32 kSafeStringCtor = 0x034300b4u;
constexpr u32 kParamF32Ctor = 0x03430524u;
constexpr u32 kResHandleCtor = 0x037e5ec0u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kGhsVecNew = 0x0420cbd8u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kFixedString64Vtable = 0x102c4794u;
constexpr u32 kEyeHighlightValuesAddr = 0x102c497cu;

constexpr u32 kParamBoolVtable = 0x102c49c4u;
constexpr u32 kParamS32Vtable = 0x102c4a54u;
constexpr u32 kParamF32Vtable = 0x102c4ae4u;
constexpr u32 kParamVec3Vtable = 0x102c4b74u;
constexpr u32 kParamStringVtable = 0x102c4c04u;

constexpr u32 kFFSDVtable = 0x102c4cdcu;
constexpr u32 kBodyVtable = 0x102c4d24u;
constexpr u32 kPersonalVtable = 0x102c4d6cu;
constexpr u32 kCommonVtable = 0x102c4db4u;
constexpr u32 kShapeVtable = 0x102c4dfcu;
constexpr u32 kHairVtable = 0x102c4e44u;
constexpr u32 kEyeVtable = 0x102c4e8cu;
constexpr u32 kEyeCtrlVtable = 0x102c4ed4u;
constexpr u32 kEyebrowVtable = 0x102c4f1cu;
constexpr u32 kNoseVtable = 0x102c4f64u;
constexpr u32 kMouthVtable = 0x102c4facu;
constexpr u32 kBeardVtable = 0x102c4ff4u;
constexpr u32 kGlassVtable = 0x102c503cu;
constexpr u32 kKorokVtable = 0x102c5084u;
constexpr u32 kGoronVtable = 0x102c50ccu;
constexpr u32 kGerudoVtable = 0x102c5114u;
constexpr u32 kRitoVtable = 0x102c515cu;
constexpr u32 kZoraVtable = 0x102c51a4u;

constexpr u32 kUMiiVtable = 0x102c5924u;
constexpr u32 kUMiiBaseVtable = 0x102c598cu;

constexpr u32 kDummyUserCstrPtrAddr = 0x1046f608u;
constexpr u32 kNormalVoiceCstrPtrAddr = 0x1046f60cu;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kEyeCtrlBaseOffsetAddr = 0x105540b0u;
constexpr u32 kRotNamesArrayAddr = 0x10554104u;
constexpr u32 kRotLabelsArrayAddr = 0x10554900u;

void assignDummyUser(sead::FixedSafeString<64>& dst) {
    const u32 dummy_cstr = *botw::guest_to_host<const be<u32>>(kDummyUserCstrPtrAddr);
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
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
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

void constructParamObj(agl::utl::IParameterObj& obj, [[maybe_unused]] u32 vtable) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &obj);
    obj.mVtable = gptr<const void>::from_raw(vtable);
#else
    obj.mParamListHead = nullptr;
    obj.mParamListTail = nullptr;
    obj.mParamListSize = 0;
    obj.mNameHash = 0;
    obj.mNext = nullptr;
    obj.mName = nullptr;
#endif
}

template <typename T> void constructParam(UMiiParam<T>& param, [[maybe_unused]] u32 vtable) {
#if BOTW_GUEST_LAYOUT
    param.constructBase(vtable);
#else
    param.mNameHash = 0;
    param.mNext = nullptr;
#endif
}

void constructStringParam(UMiiParam<sead::SafeString>& param) {
#if BOTW_GUEST_LAYOUT
    param.constructBase(kParamStringVtable);
    param.mValue.mStringTop = gptr<const char>::from_raw(kNullCharAddr);
    param.mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    param.mNameHash = 0;
    param.mNext = nullptr;
    param.mValue = sead::SafeString("");
#endif
}

constexpr u8 kStrInline = 0u;
constexpr u8 kStrCtorN = 1u;
constexpr u8 kStrCtorL = 2u;
constexpr u8 kStrDtorN = 4u;
constexpr u8 kStrDtorL = 8u;
constexpr u8 kStrCtorNL = kStrCtorN | kStrCtorL;
constexpr u8 kStrDtorLN = kStrDtorN | kStrDtorL;
constexpr u8 kStrCallAll = kStrCtorNL | kStrDtorLN;
constexpr u8 kStrObjCall = kStrCtorN | kStrDtorN;

#if BOTW_GUEST_LAYOUT
struct GuestTempStrings {
    sead::SafeString name;
    sead::SafeString label;
    sead::SafeString voice;
};

sead::SafeString* constructTempString(sead::SafeString* slot, u32 rodata_addr, bool call_ctor) {
    if (call_ctor) {
        return botw::abi::call<sead::SafeString*>(kSafeStringCtor, slot,
                                                  botw::guest_to_host<const char>(rodata_addr), 0u);
    }
    *slot = sead::SafeString::fromGuestAddr(rodata_addr);
    return slot;
}

void destroyTempString(sead::SafeString* slot, bool call_dtor) {
    if (call_dtor)
        botw::abi::call<void>(kSafeStringDtor, slot, 2u);
}

struct UMiiParamRegistrar {
    UMii& umii;
    botw::GuestLocal<GuestTempStrings> temps;

    explicit UMiiParamRegistrar(UMii& u) : umii(u) {}

    void addObj(agl::utl::IParameterObj& obj, const char*, u32 name_addr, u8 abi = kStrObjCall) {
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        umii.addObj(&obj, *name_ptr);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }

    void initBool(UMiiParam<bool>& param, bool value, const char*, u32 name_addr, u32 label_addr,
                  agl::utl::IParameterObj& obj, u8 abi = kStrCallAll) {
        const be<u8> val(static_cast<u8>(value ? 1u : 0u));
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        auto* label_ptr = constructTempString(&temps->label, label_addr, (abi & kStrCtorL) != 0u);
        paramInitBool(&param, &val, name_ptr, label_ptr, &obj);
        destroyTempString(&temps->label, (abi & kStrDtorL) != 0u);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }

    void initS32(UMiiParam<be<s32>>& param, s32 value, const char*, u32 name_addr, u32 label_addr,
                 agl::utl::IParameterObj& obj, u8 abi = kStrCallAll) {
        const be<s32> val(value);
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        auto* label_ptr = constructTempString(&temps->label, label_addr, (abi & kStrCtorL) != 0u);
        paramInitS32(&param, &val, name_ptr, label_ptr, &obj);
        destroyTempString(&temps->label, (abi & kStrDtorL) != 0u);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }

    void initF32(UMiiParam<be<f32>>& param, f32 value, const char*, u32 name_addr, u32 label_addr,
                 agl::utl::IParameterObj& obj, u8 abi = kStrCallAll) {
        const be<f32> val(value);
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        auto* label_ptr = constructTempString(&temps->label, label_addr, (abi & kStrCtorL) != 0u);
        paramInitF32(&param, &val, name_ptr, label_ptr, &obj);
        destroyTempString(&temps->label, (abi & kStrDtorL) != 0u);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }

    void initString(UMiiParam<sead::SafeString>& param, const sead::SafeString* value, const char*,
                    u32 name_addr, u32 label_addr, agl::utl::IParameterObj& obj,
                    u8 abi = kStrCallAll) {
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        auto* label_ptr = constructTempString(&temps->label, label_addr, (abi & kStrCtorL) != 0u);
        paramInitString(&param, value, name_ptr, label_ptr, &obj);
        destroyTempString(&temps->label, (abi & kStrDtorL) != 0u);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }

    void initVoiceString(UMiiParam<sead::SafeString>& param, u32 voice_cstr, const char* name,
                         u32 name_addr, u32 label_addr, agl::utl::IParameterObj& obj) {
        auto* voice_ptr = constructTempString(&temps->voice, voice_cstr, true);
        initString(param, voice_ptr, name, name_addr, label_addr, obj);
        destroyTempString(&temps->voice, true);
    }

    void initVec3(UMiiParam<sead::Vector3f>& param, const sead::Vector3f* value, const char*,
                  u32 name_addr, u32 label_addr, agl::utl::IParameterObj& obj,
                  u8 abi = kStrCtorNL) {
        auto* name_ptr = constructTempString(&temps->name, name_addr, (abi & kStrCtorN) != 0u);
        auto* label_ptr = constructTempString(&temps->label, label_addr, (abi & kStrCtorL) != 0u);
        paramInitVec3(&param, value, name_ptr, label_ptr, &obj);
        destroyTempString(&temps->label, (abi & kStrDtorL) != 0u);
        destroyTempString(&temps->name, (abi & kStrDtorN) != 0u);
    }
};
#else
struct UMiiParamRegistrar {
    UMii& umii;

    explicit UMiiParamRegistrar(UMii& u) : umii(u) {}

    void addObj(agl::utl::IParameterObj& obj, const char* name, u32, u8 = kStrObjCall) {
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        umii.addObj(&obj, *ss_name);
    }

    void initBool(UMiiParam<bool>& param, bool value, const char* name, u32, u32,
                  agl::utl::IParameterObj& obj, u8 = kStrCallAll) {
        const be<u8> val(static_cast<u8>(value ? 1u : 0u));
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        botw::GuestLocal<sead::SafeString> ss_label("");
        paramInitBool(&param, &val, ss_name.ptr(), ss_label.ptr(), &obj);
    }

    void initS32(UMiiParam<be<s32>>& param, s32 value, const char* name, u32, u32,
                 agl::utl::IParameterObj& obj, u8 = kStrCallAll) {
        const be<s32> val(value);
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        botw::GuestLocal<sead::SafeString> ss_label("");
        paramInitS32(&param, &val, ss_name.ptr(), ss_label.ptr(), &obj);
    }

    void initF32(UMiiParam<be<f32>>& param, f32 value, const char* name, u32, u32,
                 agl::utl::IParameterObj& obj, u8 = kStrCallAll) {
        const be<f32> val(value);
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        botw::GuestLocal<sead::SafeString> ss_label("");
        paramInitF32(&param, &val, ss_name.ptr(), ss_label.ptr(), &obj);
    }

    void initString(UMiiParam<sead::SafeString>& param, const sead::SafeString* value,
                    const char* name, u32, u32, agl::utl::IParameterObj& obj, u8 = kStrCallAll) {
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        botw::GuestLocal<sead::SafeString> ss_label("");
        paramInitString(&param, value, ss_name.ptr(), ss_label.ptr(), &obj);
    }

    void initVec3(UMiiParam<sead::Vector3f>& param, const sead::Vector3f* value, const char* name,
                  u32, u32, agl::utl::IParameterObj& obj, u8 = kStrCtorNL) {
        botw::GuestCString name_cstr(name);
        botw::GuestLocal<sead::SafeString> ss_name(name_cstr.cstr());
        botw::GuestLocal<sead::SafeString> ss_label("");
        paramInitVec3(&param, value, ss_name.ptr(), ss_label.ptr(), &obj);
    }
};
#endif

} // namespace

UMii* UMii::construct(UMii* self) {
    if (!self) {
#if BOTW_GUEST_LAYOUT
        self = botw::abi::call<UMii*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(UMii)));
#endif
        if (!self)
            return nullptr;
    }

    {
        botw::GuestCString umii_cstr("umii");
        botw::GuestLocal<sead::SafeString> ss_type(umii_cstr.cstr());
        self->constructIO(*ss_type, 0u);
    }

#if BOTW_GUEST_LAYOUT
    self->mUMiiBaseVtable = gptr<const void>::from_raw(kUMiiBaseVtable);
    self->mVtable = gptr<const void>::from_raw(kUMiiVtable);
#endif

    self->mUser.mStringTop = self->mUser.mBuffer;
    self->mUser.mBufferSize = 64;
#if BOTW_GUEST_LAYOUT
    self->mUser.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    self->mUser.assureTerminationImpl_();
    *botw::guest_to_host<u8>(self->mUser.mStringTop.raw()) =
        *botw::guest_to_host<const u8>(kNullCharAddr);
    self->mUser.mVtable = gptr<const void>::from_raw(kFixedString64Vtable);
#else
    self->mUser.mBuffer[0] = '\0';
    self->mUser.mBuffer[63] = '\0';
#endif

#if BOTW_GUEST_LAYOUT
    constexpr u32 kBoolV = kParamBoolVtable;
    constexpr u32 kS32V = kParamS32Vtable;
    constexpr u32 kF32V = kParamF32Vtable;
    constexpr u32 kVec3V = kParamVec3Vtable;
#else
    constexpr u32 kBoolV = 0u;
    constexpr u32 kS32V = 0u;
    constexpr u32 kF32V = 0u;
    constexpr u32 kVec3V = 0u;
    constexpr u32 kFFSDVtable = 0u;
    constexpr u32 kBodyVtable = 0u;
    constexpr u32 kPersonalVtable = 0u;
    constexpr u32 kCommonVtable = 0u;
    constexpr u32 kShapeVtable = 0u;
    constexpr u32 kHairVtable = 0u;
    constexpr u32 kEyeVtable = 0u;
    constexpr u32 kEyeCtrlVtable = 0u;
    constexpr u32 kEyebrowVtable = 0u;
    constexpr u32 kNoseVtable = 0u;
    constexpr u32 kMouthVtable = 0u;
    constexpr u32 kBeardVtable = 0u;
    constexpr u32 kGlassVtable = 0u;
    constexpr u32 kKorokVtable = 0u;
    constexpr u32 kGoronVtable = 0u;
    constexpr u32 kGerudoVtable = 0u;
    constexpr u32 kRitoVtable = 0u;
    constexpr u32 kZoraVtable = 0u;
#endif

    constructParamObj(self->ffsd, kFFSDVtable);
    constructParam(self->ffsd.no_use_ffsd, kBoolV);
    constructParam(self->ffsd.type, kS32V);

    constructParamObj(self->body, kBodyVtable);
    constructParam(self->body.race, kS32V);
    constructParam(self->body.type, kS32V);
    constructParam(self->body.number, kS32V);
    constructParam(self->body.weight, kS32V);
    constructParam(self->body.height, kS32V);

    constructParamObj(self->personal, kPersonalVtable);
    constructParam(self->personal.sex_age, kS32V);
    constructParam(self->personal.fav_color, kS32V);
    constructParam(self->personal.sub_color_1, kS32V);
    constructParam(self->personal.sub_color_2, kS32V);
    constructParam(self->personal.head_fav_color, kS32V);
    constructParam(self->personal.shoulder_fav_color, kS32V);
    constructParam(self->personal.shoulder_sub_color_1, kS32V);
    constructStringParam(self->personal.personality);
    constructStringParam(self->personal.voice_type);

    constructParamObj(self->common, kCommonVtable);
    constructParam(self->common.backpack, kS32V);
    constructParam(self->common.hat, kS32V);
    constructParam(self->common.no_hat_always, kBoolV);
    constructParam(self->common.body_correct, kS32V);
    constructParam(self->common.is_mid_age, kBoolV);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kGhsVecNew, self->common.rot, 4u,
                          static_cast<u32>(sizeof(UMiiParam<be<f32>>)), kParamF32Ctor);
#else
    for (auto& rot : self->common.rot)
        constructParam(rot, kF32V);
#endif

    constructParamObj(self->face.shape, kShapeVtable);
    constructParam(self->face.shape.jaw, kS32V);
    constructParam(self->face.shape.wrinkle, kS32V);
    constructParam(self->face.shape.make, kS32V);
    constructParam(self->face.shape.trans_v, kF32V);
    constructParam(self->face.shape.scale, kF32V);
    constructParam(self->face.shape.skin_color, kS32V);

    constructParamObj(self->face.hair, kHairVtable);
    constructParam(self->face.hair.type, kS32V);
    constructParam(self->face.hair.color, kS32V);
    constructParam(self->face.hair.flip, kBoolV);

    constructParamObj(self->face.eye, kEyeVtable);
    constructParam(self->face.eye.type, kS32V);
    constructParam(self->face.eye.color, kS32V);
    constructParam(self->face.eye.trans_u, kF32V);
    constructParam(self->face.eye.trans_v, kF32V);
    constructParam(self->face.eye.rotate, kF32V);
    constructParam(self->face.eye.scale, kF32V);
    constructParam(self->face.eye.aspect, kF32V);
    constructParam(self->face.eye.eyeball_trans_u, kF32V);
    constructParam(self->face.eye.eyeball_trans_v, kF32V);
    constructParam(self->face.eye.eyeball_scale, kF32V);
    constructParam(self->face.eye.highlight_bright, kS32V);

    constructParamObj(self->face.eye_ctrl, kEyeCtrlVtable);
    constructParam(self->face.eye_ctrl.base_offset, kVec3V);
    constructParam(self->face.eye_ctrl.translim_out, kF32V);
    constructParam(self->face.eye_ctrl.translim_in, kF32V);
    constructParam(self->face.eye_ctrl.translim_d, kF32V);
    constructParam(self->face.eye_ctrl.translim_u, kF32V);
    constructParam(self->face.eye_ctrl.neck_offset_ud, kF32V);

    constructParamObj(self->face.eyebrow, kEyebrowVtable);
    constructParam(self->face.eyebrow.type, kS32V);
    constructParam(self->face.eyebrow.color, kS32V);
    constructParam(self->face.eyebrow.trans_u, kF32V);
    constructParam(self->face.eyebrow.trans_v, kF32V);
    constructParam(self->face.eyebrow.rotate, kF32V);
    constructParam(self->face.eyebrow.scale, kF32V);
    constructParam(self->face.eyebrow.aspect, kF32V);

    constructParamObj(self->face.nose, kNoseVtable);
    constructParam(self->face.nose.type, kS32V);
    constructParam(self->face.nose.trans_v, kF32V);
    constructParam(self->face.nose.scale, kF32V);

    constructParamObj(self->face.mouth, kMouthVtable);
    constructParam(self->face.mouth.type, kS32V);
    constructParam(self->face.mouth.color, kS32V);
    constructParam(self->face.mouth.trans_v, kF32V);
    constructParam(self->face.mouth.scale, kF32V);
    constructParam(self->face.mouth.aspect, kF32V);

    constructParamObj(self->face.beard, kBeardVtable);
    constructParam(self->face.beard.mustache, kS32V);
    constructParam(self->face.beard.scale, kF32V);
    constructParam(self->face.beard.type, kS32V);
    constructParam(self->face.beard.color, kS32V);

    constructParamObj(self->face.glass, kGlassVtable);
    constructParam(self->face.glass.type, kS32V);
    constructParam(self->face.glass.color, kS32V);

    constructParamObj(self->korok, kKorokVtable);
    constructParam(self->korok.mask, kS32V);
    constructParam(self->korok.skin_color, kS32V);
    constructParam(self->korok.left_plant, kS32V);
    constructParam(self->korok.right_plant, kS32V);

    constructParamObj(self->goron, kGoronVtable);
    constructParam(self->goron.skin_color, kS32V);

    constructParamObj(self->gerudo, kGerudoVtable);
    constructParam(self->gerudo.hair, kS32V);
    constructParam(self->gerudo.hair_color, kS32V);
    constructParam(self->gerudo.glass, kS32V);
    constructParam(self->gerudo.glass_color, kS32V);
    constructParam(self->gerudo.skin_color, kS32V);
    constructParam(self->gerudo.lip_color, kS32V);

    constructParamObj(self->rito, kRitoVtable);
    constructParam(self->rito.body_color, kS32V);
    constructParam(self->rito.hair_color, kS32V);

    constructParamObj(self->zora, kZoraVtable);
    constructParam(self->zora.body_color, kS32V);

    self->mActor = nullptr;
    self->mActorParam = nullptr;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kResHandleCtor, self->mResHandle);
    self->mActorName.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    self->mActorName.mStringTop =
        *botw::guest_to_host<const gptr<const char>>(kEmptySafeStringAddr);
    assignDummyUser(self->mUser);
#else
    self->mActorName = sead::SafeString("");
#endif

    UMiiParamRegistrar reg(*self);

    reg.addObj(self->ffsd, "ffsd", 0x102c5294u, kStrInline);
    reg.initBool(self->ffsd.no_use_ffsd, false, "no_use_ffsd", 0x102c53ecu, 0x102c5898u, self->ffsd,
                 kStrInline);
    reg.initS32(self->ffsd.type, 0, "type", 0x102c529cu, 0x102c5484u, self->ffsd, kStrInline);

    reg.addObj(self->body, "body", 0x102c52a4u, kStrInline);
    reg.initS32(self->body.race, 0, "race", 0x102c52acu, 0x102c52b4u, self->body, kStrDtorLN);
    reg.initS32(self->body.type, 0, "type", 0x102c529cu, 0x102c52bcu, self->body);
    reg.initS32(self->body.number, 0, "number", 0x102c52c4u, 0x102c52ccu, self->body);
    reg.initS32(self->body.weight, 1, "weight", 0x102c52d4u, 0x102c52dcu, self->body);
    reg.initS32(self->body.height, 0, "height", 0x102c52e4u, 0x102c52ecu, self->body);

    reg.addObj(self->personal, "personal", 0x102c5580u);
    reg.initS32(self->personal.sex_age, Personal::SexAge_Man, "sex_age", 0x102c5210u, 0x102c558cu,
                self->personal);
    reg.initS32(self->personal.fav_color, 0, "fav_color", 0x102c5490u, 0x102c559cu, self->personal);
    reg.initS32(self->personal.sub_color_1, -1, "sub_color_1", 0x102c53f8u, 0x102c55b8u,
                self->personal);
    reg.initS32(self->personal.sub_color_2, -1, "sub_color_2", 0x102c5404u, 0x102c55ccu,
                self->personal);
    reg.initS32(self->personal.head_fav_color, -1, "head_fav_color", 0x102c55e0u, 0x102c55f0u,
                self->personal);
    reg.initS32(self->personal.shoulder_fav_color, -1, "shoulder_fav_color", 0x102c5618u,
                0x102c562cu, self->personal);
    reg.initS32(self->personal.shoulder_sub_color_1, -1, "shoulder_sub_color_1", 0x102c5658u,
                0x102c5670u, self->personal);
#if BOTW_GUEST_LAYOUT
    reg.initString(self->personal.personality,
                   botw::guest_to_host<const sead::SafeString>(kEmptySafeStringAddr), "personality",
                   0x102c5410u, 0x102c52f4u, self->personal);
    {
        const u32 voice_cstr = *botw::guest_to_host<const be<u32>>(kNormalVoiceCstrPtrAddr);
        reg.initVoiceString(self->personal.voice_type, voice_cstr, "voice_type", 0x102c5694u,
                            0x102c56a0u, self->personal);
    }
#else
    {
        const sead::SafeString empty("");
        const sead::SafeString voice("Normal1");
        reg.initString(self->personal.personality, &empty, "personality", 0u, 0u, self->personal);
        reg.initString(self->personal.voice_type, &voice, "voice_type", 0u, 0u, self->personal);
    }
#endif

    reg.addObj(self->common, "common", 0x102c52fcu);
    reg.initS32(self->common.backpack, -1, "backpack", 0x102c56b4u, 0x102c539cu, self->common);
    reg.initS32(self->common.hat, -1, "hat", 0x102c5238u, 0x102c5304u, self->common);
    reg.initBool(self->common.no_hat_always, false, "no_hat_always", 0x102c549cu, 0x102c53acu,
                 self->common);
    reg.initS32(self->common.body_correct, 0, "body_correct", 0x102c56c0u, 0x102c56d0u,
                self->common);
    reg.initBool(self->common.is_mid_age, false, "is_mid_age", 0x102c56e0u, 0x102c56ecu,
                 self->common);
    {
        const be<f32> zero(0.0f);
        for (u32 i = 0; i < 4u; ++i) {
#if BOTW_GUEST_LAYOUT
            const auto* name = reinterpret_cast<const sead::SafeString*>(
                safeArrayAt4<8u>(botw::guest_to_host<u8>(kRotNamesArrayAddr), i));
            const auto* label = reinterpret_cast<const sead::SafeString*>(
                safeArrayAt4<8u>(botw::guest_to_host<u8>(kRotLabelsArrayAddr), i));
            auto* param = reinterpret_cast<UMiiParam<be<f32>>*>(
                safeArrayAt4<16u>(reinterpret_cast<u8*>(self->common.rot), i));
            paramInitF32(param, &zero, name, label, &self->common);
#else
            static constexpr const char* kRotNames[4] = {
                "rot_cravicle",
                "rot_arm",
                "rot_leg",
                "rot_crotch",
            };
            reg.initF32(self->common.rot[i], 0.0f, kRotNames[i], 0u, 0u, self->common);
            (void)zero;
#endif
        }
    }

    reg.addObj(self->face.shape, "shape", 0x102c524cu);
    reg.initS32(self->face.shape.jaw, 0, "jaw", 0x102c523cu, 0x102c54acu, self->face.shape);
    reg.initS32(self->face.shape.wrinkle, 0, "wrinkle", 0x102c5218u, 0x102c530cu, self->face.shape);
    reg.initS32(self->face.shape.make, 0, "make", 0x102c5314u, 0x102c531cu, self->face.shape);
    reg.initF32(self->face.shape.trans_v, 0.0f, "trans_v", 0x102c5220u, 0x102c54b8u,
                self->face.shape);
    reg.initF32(self->face.shape.scale, 1.0f, "scale", 0x102c5254u, 0x102c5324u, self->face.shape);
    reg.initS32(self->face.shape.skin_color, 0, "skin_color", 0x102c570cu, 0x102c54c4u,
                self->face.shape);

    reg.addObj(self->face.hair, "hair", 0x102c532cu);
    reg.initS32(self->face.hair.type, Hair::Type_Invalid, "type", 0x102c529cu, 0x102c5334u,
                self->face.hair);
    reg.initS32(self->face.hair.color, 1, "color", 0x102c525cu, 0x102c54d0u, self->face.hair);
    reg.initBool(self->face.hair.flip, false, "flip", 0x102c533cu, 0x102c5344u, self->face.hair);

    reg.addObj(self->face.eye, "eye", 0x102c5240u);
    reg.initS32(self->face.eye.type, 2, "type", 0x102c529cu, 0x102c52bcu, self->face.eye);
    reg.initS32(self->face.eye.color, 0, "color", 0x102c525cu, 0x102c54dcu, self->face.eye);
    reg.initF32(self->face.eye.trans_v, 12.0f, "trans_v", 0x102c5220u, 0x102c54b8u, self->face.eye);
    reg.initF32(self->face.eye.trans_u, 2.0f, "trans_u", 0x102c5228u, 0x102c54e8u, self->face.eye);
    reg.initF32(self->face.eye.rotate, 0.0f, "rotate", 0x102c534cu, 0x102c5354u, self->face.eye);
    reg.initF32(self->face.eye.scale, 4.0f, "scale", 0x102c5254u, 0x102c5324u, self->face.eye);
    reg.initF32(self->face.eye.aspect, 3.0f, "aspect", 0x102c535cu, 0x102c54f4u, self->face.eye,
                kStrCtorNL);
    reg.initF32(self->face.eye.eyeball_trans_u, 0.0f, "eyeball_trans_u", 0x102c53bcu, 0x102c5718u,
                self->face.eye, kStrCtorNL);
    reg.initF32(self->face.eye.eyeball_trans_v, 0.0f, "eyeball_trans_v", 0x102c53ccu, 0x102c5734u,
                self->face.eye, kStrDtorN);
    reg.initF32(self->face.eye.eyeball_scale, 0.0f, "eyeball_scale", 0x102c5500u, 0x102c5750u,
                self->face.eye, kStrCtorL);
    reg.initS32(self->face.eye.highlight_bright, 0, "highlight_bright", 0x102c576cu, 0x102c541cu,
                self->face.eye, kStrCtorL);
#if BOTW_GUEST_LAYOUT
    const auto* highlight = reinterpret_cast<const be<f32>*>(
        safeArrayAt4<4u>(botw::guest_to_host<u8>(kEyeHighlightValuesAddr), 0u));
    self->face.eye.highlight_value = static_cast<f32>(*highlight);
#else
    self->face.eye.highlight_value = 1.0f;
#endif

    reg.addObj(self->face.eye_ctrl, "eye_ctrl", 0x102c5780u, kStrInline);
#if BOTW_GUEST_LAYOUT
    reg.initVec3(self->face.eye_ctrl.base_offset,
                 botw::guest_to_host<const sead::Vector3f>(kEyeCtrlBaseOffsetAddr), "base_offset",
                 0x102c5438u, 0x102c5444u, self->face.eye_ctrl, kStrCtorNL);
#else
    {
        const sead::Vector3f base_offset{0.0f, 0.03f, 0.0f};
        reg.initVec3(self->face.eye_ctrl.base_offset, &base_offset, "base_offset", 0u, 0u,
                     self->face.eye_ctrl, kStrCtorNL);
    }
#endif
    reg.initF32(self->face.eye_ctrl.translim_out, 0.2f, "translim_out", 0x102c578cu, 0x102c579cu,
                self->face.eye_ctrl, kStrCtorL);
    reg.initF32(self->face.eye_ctrl.translim_in, 0.12f, "translim_in", 0x102c5460u, 0x102c57b0u,
                self->face.eye_ctrl, kStrCtorL);
    reg.initF32(self->face.eye_ctrl.translim_d, 0.3f, "translim_d", 0x102c57c4u, 0x102c57d0u,
                self->face.eye_ctrl, kStrCtorNL);
    reg.initF32(self->face.eye_ctrl.translim_u, 0.1f, "translim_u", 0x102c57e4u, 0x102c57f0u,
                self->face.eye_ctrl, kStrCtorL);
    reg.initF32(self->face.eye_ctrl.neck_offset_ud, 0.0f, "neck_offset_ud", 0x102c5804u,
                0x102c5510u, self->face.eye_ctrl, kStrCtorL);

    reg.addObj(self->face.eyebrow, "eyebrow", 0x102c5230u, kStrInline);
    reg.initS32(self->face.eyebrow.type, 0, "type", 0x102c529cu, 0x102c52bcu, self->face.eyebrow,
                kStrCtorNL);
    reg.initS32(self->face.eyebrow.color, 1, "color", 0x102c525cu, 0x102c5244u, self->face.eyebrow,
                kStrCtorL);
    reg.initF32(self->face.eyebrow.trans_v, 7.0f, "trans_v", 0x102c5220u, 0x102c54b8u,
                self->face.eyebrow, kStrCtorL);
    reg.initF32(self->face.eyebrow.trans_u, 2.0f, "trans_u", 0x102c5228u, 0x102c54e8u,
                self->face.eyebrow, kStrCtorL);
    reg.initF32(self->face.eyebrow.rotate, 0.0f, "rotate", 0x102c534cu, 0x102c5354u,
                self->face.eyebrow, kStrCtorL);
    reg.initF32(self->face.eyebrow.scale, 4.0f, "scale", 0x102c5254u, 0x102c5324u,
                self->face.eyebrow, kStrCtorNL);
    reg.initF32(self->face.eyebrow.aspect, 3.0f, "aspect", 0x102c535cu, 0x102c54f4u,
                self->face.eyebrow, kStrDtorN);

    reg.addObj(self->face.nose, "nose", 0x102c5364u, kStrInline);
    reg.initS32(self->face.nose.type, 1, "type", 0x102c529cu, 0x102c52bcu, self->face.nose,
                kStrCtorNL);
    reg.initF32(self->face.nose.trans_v, 9.0f, "trans_v", 0x102c5220u, 0x102c54b8u, self->face.nose,
                kStrCtorL);
    reg.initF32(self->face.nose.scale, 4.0f, "scale", 0x102c5254u, 0x102c5324u, self->face.nose,
                kStrCtorL);

    reg.addObj(self->face.mouth, "mouth", 0x102c5264u, kStrInline);
    reg.initS32(self->face.mouth.type, 3, "type", 0x102c529cu, 0x102c52bcu, self->face.mouth,
                kStrCtorNL);
    reg.initS32(self->face.mouth.color, 0, "color", 0x102c525cu, 0x102c5814u, self->face.mouth,
                kStrCtorL);
    reg.initF32(self->face.mouth.trans_v, 13.0f, "trans_v", 0x102c5220u, 0x102c54b8u,
                self->face.mouth, kStrCtorL);
    reg.initF32(self->face.mouth.scale, 4.0f, "scale", 0x102c5254u, 0x102c5324u, self->face.mouth,
                kStrCtorL);
    reg.initF32(self->face.mouth.aspect, 3.0f, "aspect", 0x102c535cu, 0x102c54f4u, self->face.mouth,
                kStrCtorNL);

    reg.addObj(self->face.beard, "beard", 0x102c526cu, kStrInline);
    reg.initS32(self->face.beard.mustache, 0, "mustache", 0x102c5824u, 0x102c53dcu,
                self->face.beard, kStrCtorL);
    reg.initF32(self->face.beard.scale, 0.0f, "scale", 0x102c5254u, 0x102c5830u, self->face.beard,
                kStrCtorL);
    reg.initS32(self->face.beard.type, 0, "type", 0x102c529cu, 0x102c5840u, self->face.beard,
                kStrCtorNL);
    reg.initS32(self->face.beard.color, 0, "color", 0x102c525cu, 0x102c5534u, self->face.beard,
                kStrInline);

    reg.addObj(self->face.glass, "glass", 0x102c5274u, kStrCtorN);
    reg.initS32(self->face.glass.type, 0, "type", 0x102c529cu, 0x102c52bcu, self->face.glass,
                kStrCtorL);
    reg.initS32(self->face.glass.color, 0, "color", 0x102c525cu, 0x102c5244u, self->face.glass,
                kStrCtorNL);

    reg.addObj(self->korok, "korog", 0x102c527cu, kStrInline);
    reg.initS32(self->korok.mask, 0, "mask", 0x102c536cu, 0x102c5374u, self->korok, kStrCtorL);
    reg.initS32(self->korok.skin_color, 0, "skin_color", 0x102c570cu, 0x102c54c4u, self->korok,
                kStrCtorL);
    reg.initS32(self->korok.left_plant, 0, "left_plant", 0x102c5854u, 0x102c5540u, self->korok,
                kStrCtorNL);
    reg.initS32(self->korok.right_plant, 0, "right_plant", 0x102c546cu, 0x102c5554u, self->korok,
                kStrInline);

    reg.addObj(self->goron, "goron", 0x102c5284u, kStrCtorN);
    reg.initS32(self->goron.skin_color, 0, "skin_color", 0x102c570cu, 0x102c54c4u, self->goron,
                kStrCtorL);

    reg.addObj(self->gerudo, "gerudo", 0x102c537cu, kStrCtorN);
    reg.initS32(self->gerudo.hair, 0, "hair", 0x102c532cu, 0x102c5248u, self->gerudo, kStrCtorL);
    reg.initS32(self->gerudo.hair_color, 0, "hair_color", 0x102c5860u, 0x102c54d0u, self->gerudo,
                kStrCtorL);
    reg.initS32(self->gerudo.glass, 0, "glass", 0x102c5274u, 0x102c5384u, self->gerudo, kStrCtorL);
    reg.initS32(self->gerudo.glass_color, 0, "glass_color", 0x102c5478u, 0x102c586cu, self->gerudo,
                kStrCtorNL);
    reg.initS32(self->gerudo.skin_color, 0, "skin_color", 0x102c570cu, 0x102c54c4u, self->gerudo,
                kStrInline);
    reg.initS32(self->gerudo.lip_color, 0, "lip_color", 0x102c5568u, 0x102c5574u, self->gerudo,
                kStrCtorNL);

    reg.addObj(self->rito, "rito", 0x102c538cu, kStrInline);
    reg.initS32(self->rito.body_color, 0, "body_color", 0x102c587cu, 0x102c5888u, self->rito,
                kStrCtorNL);
    reg.initS32(self->rito.hair_color, -1, "hair_color", 0x102c5860u, 0x102c54d0u, self->rito,
                kStrDtorN);

    reg.addObj(self->zora, "zora", 0x102c5394u, kStrInline);
    reg.initS32(self->zora.body_color, 0, "body_color", 0x102c587cu, 0x102c5888u, self->zora,
                kStrCtorNL);

    return self;
}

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

BOTW_EXPORT(0x0342c838, &UMii::construct);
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
