// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCleaningAround.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerCleaningAround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe78u, 0x10490eecu, 0x101c9718u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c96f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c96e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c96d8u>>(type);
}

void PlayerCleaningAround::loadParams_() { getStaticParam(&mCleaningTime_s, "CleaningTime"); }

BOTW_EXPORT(0x02c6846c, &PlayerCleaningAround::loadParams_);
BOTW_EXPORT(0x02c68110, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c68774, &PlayerCleaningAround::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02c680a4,
            &constructActionWithPad<PlayerCleaningAround, 0x101c977cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
