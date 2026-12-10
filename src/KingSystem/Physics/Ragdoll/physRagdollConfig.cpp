// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollConfig.h"

namespace ksys::phys {

namespace {

void initFloatParam(agl::utl::Parameter<f32>& param, f32 value, const char* name, u32 label_addr,
                    agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(label_addr));
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(0x102b32a6u));
    param.initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
    param.mValue = value;
#else
    (void)label_addr;
    param.init(value, name, "", "", obj);
#endif
}

} // namespace

RagdollConfig* constructRagdollConfig(RagdollConfig* self) {
    if (!self) {
        self = botw::abi::call<RagdollConfig*>(agl::utl::kOperatorNew,
                                               static_cast<u32>(sizeof(RagdollConfig)));
        if (!self)
            return nullptr;
    }
    new (self) RagdollConfig();
    return self;
}

RagdollConfig::RagdollConfig()
    : agl::utl::IParameterIO(), mImpactArrayVtable(nullptr), mObj(),
      mImpulseUseRate(kParamF32Vtable), mImpulsePower(kParamF32Vtable),
      mLargeAttackRate(kParamF32Vtable), mBlastOffAttackRateSmall(kParamF32Vtable),
      mBlastOffAttackRateLarge(kParamF32Vtable), mSpecialAttackRate(kParamF32Vtable) {
    botw::GuestLocal<sead::SafeString> io_name(botw::guest_rodata_cstr("rgconfig"));
    constructIO(*io_name, 0u);
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kVtable);
    mImpactArrayVtable = gptr<const void>::from_raw(kArrayVtable);
    botw::abi::call<void>(kConstructArrayFn, &mImpactImpulseInfo[0], 2u,
                          static_cast<u32>(sizeof(ImpactImpulseInfo)), kImpactImpulseInfoCtor);
#endif
    initFloatParam(mImpulseUseRate, 0.5f, "ImpulseUseRate", 0x102b3b8cu, &mObj);
    initFloatParam(mImpulsePower, 0.1f, "ImpulsePower", 0x102b3c44u, &mObj);
    initFloatParam(mLargeAttackRate, 1.5f, "LargeAttackRate", 0x102b3bb0u, &mObj);
    initFloatParam(mBlastOffAttackRateSmall, 2.0f, "BlastOffAttackRateSmall", 0x102b3c60u, &mObj);
    initFloatParam(mBlastOffAttackRateLarge, 3.0f, "BlastOffAttackRateLarge", 0x102b3c94u, &mObj);
    initFloatParam(mSpecialAttackRate, 10.0f, "SpecialAttackRate", 0x102b3b58u, &mObj);

    for (s32 i = 0; i < 2; ++i) {
        botw::GuestLocal<sead::FixedSafeString<128>> name(sead::SafeString::NoInitTag{});
#if BOTW_GUEST_LAYOUT
        const sead::SafeString* formatted = botw::abi::call<const sead::SafeString*>(
            kFormatFixedSafeString128, name.ptr(), botw::guest_rodata_cstr("ImpactImpulseInfo%02d"),
            i + 1);
        addList(reinterpret_cast<agl::utl::IParameterList*>(&mImpactImpulseInfo[i]), *formatted);
#else
        (void)name;
#endif
    }

    botw::GuestLocal<sead::SafeString> obj_name(botw::guest_rodata_cstr("AttackTypeImpulseData"));
    addObj(&mObj, *obj_name);
}

BOTW_EXPORT(0x0333fb20, &constructRagdollConfig);

} // namespace ksys::phys
