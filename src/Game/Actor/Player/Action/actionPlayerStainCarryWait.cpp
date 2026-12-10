// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStainCarryWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerStainCarryWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049003cu, 0x104910d8u, 0x101d9244u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9204u>>(type);
}

void PlayerStainCarryWait::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10469978u);
    if (gval_1 == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x02eb6e94u, gval_1);
}

BOTW_EXPORT(0x02cdaf60, &PlayerStainCarryWait::leave_);
BOTW_EXPORT(0x02cdb2a8, &PlayerStainCarryWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdb3e8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
