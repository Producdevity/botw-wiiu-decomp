// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFall.h"

namespace uking::action {

void PlayerFall::loadParams_() {
    getStaticParam(&mNoClimbTime_s, "NoClimbTime");
    getStaticParam(&mNoClimbTimeTired_s, "NoClimbTimeTired");
    getStaticParam(&mNoDispDisableAppTime_s, "NoDispDisableAppTime");
}

bool PlayerFall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101ceab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ceaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cea80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cea70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cea60u>>(type);
}

bool PlayerFall::isChangeable() const { return true; }

BOTW_EXPORT(0x02c8d6c4, &PlayerFall::loadParams_);

BOTW_EXPORT(0x02c8da10, &PlayerFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8db50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c8dba4, &PlayerFall::isChangeable);

} // namespace uking::action
