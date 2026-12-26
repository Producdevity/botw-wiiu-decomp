// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniNeckSpinBeam.h"
#include "Game/Actor/Action/actionCommon.h"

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

void GuardianMiniNeckSpinBeam::calc_() {
    botw::abi::call<void>(0x02112608u, this);
    botw::GuestLocal<sead::Vector3f> beam_pos;
    if (botw::abi::call<u32>(0x02273888u, this, beam_pos.ptr()) != 0u) {
        botw::abi::call<void>(0x02b144e4u, detail::fieldPtr(this, 0x64), beam_pos.ptr());
        mBeamPos = *beam_pos;
    }
    if (botw::abi::call<u32>(0x02273d58u, this) != 0u) {
        botw::abi::call<void>(0x02950958u, detail::ptrOf(mActor), static_cast<f32>(mNeckAngle),
                              0.0f);
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02273e44, &GuardianMiniNeckSpinBeam::loadParams_);

BOTW_EXPORT(0x02274100, &GuardianMiniNeckSpinBeam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02273db4, &GuardianMiniNeckSpinBeam::calc_);

} // namespace uking::action
