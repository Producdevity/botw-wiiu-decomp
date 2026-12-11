// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindmill_Wing.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>

namespace uking::action {

void Windmill_Wing::loadParams_() {
    getStaticParam(&mStartFrameRange_s, "StartFrameRange");
    getStaticParam(&mASPlaySpeedMin_s, "ASPlaySpeedMin");
    getStaticParam(&mASPlaySpeedMax_s, "ASPlaySpeedMax");
    getStaticParam(&mASPlaySpeedMinWindPower_s, "ASPlaySpeedMinWindPower");
    getStaticParam(&mASPlaySpeedMaxWindPower_s, "ASPlaySpeedMaxWindPower");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mIsTurnToWindDir_s, "IsTurnToWindDir");
}

bool Windmill_Wing::init_(sead::Heap* heap) { return true; }

void Windmill_Wing::leave_() {}

bool Windmill_Wing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b02cu, 0x1048b028u, 0x100bd6d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd6c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd6b0u>>(type);
}

void Windmill_Wing::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    mInitPhase = (std::bit_cast<f32>((r >> 9) | 0x3f800000u) - 1.0f) * 1.5707963705062866f;
    detail::vcallAt<void>(this, 0x0c, 0x104, 1u);
    detail::vcallAt<void>(this, 0x0c, 0x10c);
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsTurnToWindDir_s)) != 0) {
        detail::vcallAt<void>(this, 0x0c, 0x114, 1.0f);
    }
}

void Windmill_Wing::calc_() {
    detail::vcallAt<void>(this, 0xc, 0x104, 0u);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsTurnToWindDir_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x114, 0.0f);
}

BOTW_EXPORT(0x02469934, &Windmill_Wing::enter_);
BOTW_EXPORT(0x02469a00, &Windmill_Wing::calc_);
BOTW_EXPORT(0x02469a6c, &Windmill_Wing::loadParams_);

BOTW_EXPORT(0x024698d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246992c, &Windmill_Wing::init_);
BOTW_EXPORT(0x02469a68, &Windmill_Wing::leave_);
BOTW_EXPORT(0x0246a48c, &Windmill_Wing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
