// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardJustFall.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGuardJustFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff30u, 0x10490fd0u, 0x101cfef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfeb8u>>(type);
}

void PlayerGuardJustFall::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 2u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cff0cu), 1u,
                          -1.0f);
}

void PlayerGuardJustFall::calc_() {
    detail::vcallAt<void>(this, 0xc, 0x104);
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02c9463c, &PlayerGuardJustFall::enter_);
BOTW_EXPORT(0x02c94694, &PlayerGuardJustFall::calc_);
BOTW_EXPORT(0x02c949ac, &PlayerGuardJustFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c94aec, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c945d8,
            &constructActionWithPad<PlayerGuardJustFall, 0x101cff2cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
