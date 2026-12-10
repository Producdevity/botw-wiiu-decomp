// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTornadoMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TornadoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad00u, 0x1048acfcu, 0x100b3358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3338u>>(type);
}

bool TornadoMove::init_(sead::Heap* heap) { return true; }

void TornadoMove::loadParams_() {
    getStaticParam(&mMaxAmplitude_s, "MaxAmplitude");
    getStaticParam(&mMinAmplitude_s, "MinAmplitude");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mAmplitudeAddRate_s, "AmplitudeAddRate");
    getStaticParam(&mDeleteTimer_s, "DeleteTimer");
    getStaticParam(&mFrequency_s, "Frequency");
    getStaticParam(&mIgnoreHitFrame_s, "IgnoreHitFrame");
}

void TornadoMove::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x84);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x03485c18u, val_1);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x84);
    botw::abi::call<void>(0x03485f68u, val_3);
    detail::writeField<u32>(this, 0x84, static_cast<u32>(0u));
}

BOTW_EXPORT(0x0242dce4, &TornadoMove::leave_);
BOTW_EXPORT(0x0242df48, &TornadoMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242d55c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242d5b0, &TornadoMove::init_);
BOTW_EXPORT(0x0242dd34, &TornadoMove::loadParams_);

} // namespace uking::action
