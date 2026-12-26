// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSitEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSitEnd::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049000cu, 0x104910acu, 0x101d7f08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7ee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7ed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7ec8u>>(type);
}

void PlayerSitEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d7f20u), 1u,
                          -1.0f);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a37cu, res_1, 0.0f);
}

void PlayerSitEnd::calc_() {
    botw::abi::call<void>(0x02d7af44u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370e3bcu, val_1, 0x0u, 0x0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

void PlayerSitEnd::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a37cu, res_1, 1.0f);
}

BOTW_EXPORT(0x02cd278c, &PlayerSitEnd::enter_);
BOTW_EXPORT(0x02cd27f0, &PlayerSitEnd::calc_);
BOTW_EXPORT(0x02cd284c, &PlayerSitEnd::leave_);
BOTW_EXPORT(0x02cd2b4c, &PlayerSitEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd2c8c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd2728, &constructActionWithPad<PlayerSitEnd, 0x101d7f3cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
