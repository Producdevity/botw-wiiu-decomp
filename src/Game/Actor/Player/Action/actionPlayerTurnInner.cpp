// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTurnInner.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerTurnInner::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490090u, 0x10491134u, 0x101db7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db760u>>(type);
}

void PlayerTurnInner::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    detail::vcallAt<void>(this, 0xc, 0x10c);
    detail::vcallAt<void>(this, 0xc, 0x114);
}

void PlayerTurnInner::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        if (res_1 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
        if (res_3 == 0) {
            if (res_1 == 0) {
                return;
            }
            detail::vcallAt<void>(this, 0xc, 0x11c, res_1);
            return;
        } else {
            if (res_1 == 0) {
                return;
            }
            botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
            return;
        }
    }
}

void PlayerTurnInner::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a2b8u, res_1, 1.0f);
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02cec3a4, &PlayerTurnInner::enter_);
BOTW_EXPORT(0x02cec3f8, &PlayerTurnInner::calc_);
BOTW_EXPORT(0x02cec4bc, &PlayerTurnInner::leave_);
BOTW_EXPORT(0x02cec348, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ced420, &PlayerTurnInner::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
