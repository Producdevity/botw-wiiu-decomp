// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetOpenState.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetOpenState::loadParams_() { getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox"); }

bool SetOpenState::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a52cu, 0x1048a530u, 0x1009bd9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bd8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bd7cu>>(type);
}

BOTW_EXPORT(0x023a7b34, &constructAction<SetOpenState, 0x1009bdd4u>);
BOTW_EXPORT(0x023a7ba0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a7cbc, &SetOpenState::loadParams_);
BOTW_EXPORT(0x023a7fb4, &SetOpenState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
