// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowSkyShootMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ArrowSkyShootMove::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mSkyShootDist_s, "SkyShootDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mPosOffset_d, "PosOffset");
}

bool ArrowSkyShootMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876c8u, 0x104876c4u, 0x1001d218u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001d1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d1e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d1d8u>>(type);
}

void ArrowSkyShootMove::calc_() { botw::abi::tail_call<void>(0x020e45dcu, this); }

void ArrowSkyShootMove::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_1 & 0xffffffdfu)));
    botw::abi::tail_call<void>(0x020e5140u, this);
}

BOTW_EXPORT(0x020e9318, &ArrowSkyShootMove::leave_);
BOTW_EXPORT(0x020e9314, &ArrowSkyShootMove::calc_);
BOTW_EXPORT(0x020e932c, &ArrowSkyShootMove::loadParams_);

BOTW_EXPORT(0x020ea378, &ArrowSkyShootMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
