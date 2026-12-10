// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamNeckSpin.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BeamNeckSpin::loadParams_() {
    botw::abi::call<void>(0x02309b98u, this); // uking::action::NeckSpin::loadParams_
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDirection_s, "BeamDirection");
    getMapUnitParam(&mBeamRange_m, "BeamRange");
}

bool BeamNeckSpin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048796cu, 0x10487970u, 0x10024588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487964u, 0x10487968u, 0x10024578u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x10024568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10024558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10024548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024528u>>(type);
}

void BeamNeckSpin::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02309a88u, this);
    mFlags.set(Flag_Changeable);
    botw::abi::call<void>(0x02b140d4u, detail::fieldPtr(this, 0x64), 0u);
}

void BeamNeckSpin::leave_() {
    botw::abi::call<void>(0x02b14274u, detail::fieldPtr(this, 0x64), 0u);
    botw::abi::call<void>(0x02309b60u, this);
}

BOTW_EXPORT(0x021125c4, &BeamNeckSpin::enter_);
BOTW_EXPORT(0x0211263c, &BeamNeckSpin::leave_);
BOTW_EXPORT(0x02112678, &BeamNeckSpin::loadParams_);

BOTW_EXPORT(0x0211291c, &BeamNeckSpin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
