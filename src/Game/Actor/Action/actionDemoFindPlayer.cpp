// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoFindPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e28u, 0x10487e2cu, 0x10030174u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x10030164u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10030154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10030144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10030134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030114u>>(type);
}

void DemoFindPlayer::loadParams_() { botw::abi::tail_call<void>(0x0242a698u, this); }

BOTW_EXPORT(0x02157574, &DemoFindPlayer::loadParams_);
BOTW_EXPORT(0x0215766c, &DemoFindPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02157460, &constructActionWithPad<DemoFindPlayer, 0x1003018cu, 0x0242a57cu, 0x24u>);

} // namespace uking::action
