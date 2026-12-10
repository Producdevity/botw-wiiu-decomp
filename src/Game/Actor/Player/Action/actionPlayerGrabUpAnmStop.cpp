// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabUpAnmStop.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabUpAnmStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff20u, 0x10490fc0u, 0x101cf908u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf8e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf8d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf8c8u>>(type);
}

void PlayerGrabUpAnmStop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
}

void PlayerGrabUpAnmStop::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::tail_call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c92cf4, &PlayerGrabUpAnmStop::enter_);
BOTW_EXPORT(0x02c92d30, &PlayerGrabUpAnmStop::calc_);
BOTW_EXPORT(0x02c93014, &PlayerGrabUpAnmStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c93154, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c92c90,
            &constructActionWithPad<PlayerGrabUpAnmStop, 0x101cf92cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
