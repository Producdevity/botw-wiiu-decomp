// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Effect/Actor/Action/actionEmitEffectLoopAction.h"

namespace ksys::eft {

void EmitEffectLoopAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    auto load_f32 = [this](gptr<const be<f32>>* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        botw::GuestLocal<gptr<const be<f32>>> def(
            botw::abi::call<const be<f32>*>(kGetDefaultFloat));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x031ae6e0u;
        getDynamicParamImpl<0x031ae9b0u, false>(out, key.ptr(), pmf.ptr(), def.ptr());
    };
    auto load_bool = [this](gptr<const be<bool>>* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        botw::GuestLocal<gptr<const be<bool>>> def(
            botw::abi::call<const be<bool>*>(kGetDefaultBool));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x031ae724u;
        getDynamicParamImpl<0x031aeb40u, false>(out, key.ptr(), pmf.ptr(), def.ptr());
    };
    auto load_str = [this](sead::SafeString* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        const auto* def = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x031ae800u, true>(out, key.ptr(), pmf.ptr(), def);
    };

    load_f32(&mScale_d, "Scale");
    load_f32(&mX_d, "X");
    load_f32(&mY_d, "Y");
    load_f32(&mZ_d, "Z");
    load_f32(&mRX_d, "RX");
    load_f32(&mRY_d, "RY");
    load_f32(&mRZ_d, "RZ");
    load_f32(&mR_d, "R");
    load_f32(&mG_d, "G");
    load_f32(&mB_d, "B");
    load_f32(&mA_d, "A");
    load_bool(&mOverWrite_d, "OverWrite");
    load_bool(&mNoFade_d, "NoFade");
    load_str(&mActor_d, "Actor");
    load_str(&mInstanceName_d, "InstanceName");
    load_str(&mELinkKey_d, "ELinkKey");
    load_str(&mOption_d, "Option");
    load_bool(&mCutChangeReset_d, "CutChangeReset");
#endif
}

BOTW_EXPORT(0x031ac9f8, &EmitEffectLoopAction::loadParams_);

} // namespace ksys::eft
