// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSitStart.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSitStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490010u, 0x104910b0u, 0x101d8084u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8044u>>(type);
}

void PlayerSitStart::calc_() {
    botw::abi::call<void>(0x02d7af44u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370e3bcu, val_1, 0x0u, 0x0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

void PlayerSitStart::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a37cu, res_1, 1.0f);
}

BOTW_EXPORT(0x02cd3240, &PlayerSitStart::calc_);
BOTW_EXPORT(0x02cd329c, &PlayerSitStart::leave_);
BOTW_EXPORT(0x02cd359c, &PlayerSitStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd36dc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd2ce8, &constructActionWithPad<PlayerSitStart, 0x101d80bcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
