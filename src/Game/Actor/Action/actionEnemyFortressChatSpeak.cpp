// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatSpeak.h"

namespace uking::action {

bool EnemyFortressChatSpeak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488188u, 0x1048818cu, 0x10039134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488168u, 0x1048816cu, 0x10039124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100390dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100390ccu>>(type);
}

void EnemyFortressChatSpeak::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02186788u, this, params);
}
void EnemyFortressChatSpeak::calc_() { botw::abi::tail_call<void>(0x02186844u, this); }
void EnemyFortressChatSpeak::leave_() { botw::abi::tail_call<void>(0x0218693cu, this); }
void EnemyFortressChatSpeak::loadParams_() { botw::abi::tail_call<void>(0x02186940u, this); }

BOTW_EXPORT(0x0218602c, &EnemyFortressChatSpeak::enter_);
BOTW_EXPORT(0x02186030, &EnemyFortressChatSpeak::calc_);
BOTW_EXPORT(0x02186034, &EnemyFortressChatSpeak::leave_);
BOTW_EXPORT(0x02186230, &EnemyFortressChatSpeak::loadParams_);
BOTW_EXPORT(0x02186360, &EnemyFortressChatSpeak::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
