// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSkin.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSkin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490018u, 0x104910b8u, 0x101d8394u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8354u>>(type);
}

void PlayerSkin::loadParams_() { getStaticParam(&mWaitTime_s, "WaitTime"); }

BOTW_EXPORT(0x02cd40c8, &PlayerSkin::loadParams_);
BOTW_EXPORT(0x02cd43cc, &PlayerSkin::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd450c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd3e00, &constructActionWithPad<PlayerSkin, 0x101d83dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
