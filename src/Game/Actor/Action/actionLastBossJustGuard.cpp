// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossJustGuard.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LastBossJustGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898e4u, 0x104898e8u, 0x1007795cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007794cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007793cu>>(type);
}

void LastBossJustGuard::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x037946f0u, this, detail::globalPtr(0x10077970u), 0u, 0u, 0u,
                               -1.0f);
}

void LastBossJustGuard::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_2 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        u32 res_3 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_3 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

bool LastBossJustGuard::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x022d298c, &LastBossJustGuard::enter_);
BOTW_EXPORT(0x022d29ac, &LastBossJustGuard::calc_);
BOTW_EXPORT(0x022d2db0, &LastBossJustGuard::isFinished);
BOTW_EXPORT(0x022d28cc, &constructAction<LastBossJustGuard, 0x10077990u>);
BOTW_EXPORT(0x022d2930, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d2cec, &LastBossJustGuard::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
