// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniNeckSpinBeam.h"

namespace uking::action {

void GuardianMiniNeckSpinBeam::loadParams_() {
    botw::abi::call<void>(0x02112678u, this); // uking::action::BeamNeckSpin::loadParams_
    getStaticParam(&mSpinNum_s, "SpinNum");
    getStaticParam(&mMaxLengthTime_s, "MaxLengthTime");
    getStaticParam(&mIsStraight_s, "IsStraight");
}

bool GuardianMiniNeckSpinBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048932cu, 0x10489328u, 0x10069568u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048796cu, 0x10487970u, 0x10069558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487964u, 0x10487968u, 0x10069548u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x10069538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10069528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10069518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100694f8u>>(type);
}

BOTW_EXPORT(0x02273e44, &GuardianMiniNeckSpinBeam::loadParams_);

BOTW_EXPORT(0x02274100, &GuardianMiniNeckSpinBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
