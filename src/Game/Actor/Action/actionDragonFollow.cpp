// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonFollow.h"

namespace uking::action {

bool DragonFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fa0u, 0x10487f9cu, 0x10034088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x10034078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034038u>>(type);
}

void DragonFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02067bd8u, this, params);
}

void DragonFollow::loadParams_() {
    botw::abi::call<void>(0x020680acu, this);
    getStaticParam(&mDungeonName_s, "DungeonName");
}

BOTW_EXPORT(0x0216a95c, &DragonFollow::loadParams_);
BOTW_EXPORT(0x0216a658, &DragonFollow::enter_);
BOTW_EXPORT(0x0216ae88, &DragonFollow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
