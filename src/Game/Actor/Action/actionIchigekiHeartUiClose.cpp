// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartUiClose.h"
#include "Game/Actor/Action/actorCastView.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IchigekiHeartUiClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048700cu, 0x10487010u, 0x1000eb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000eb20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000eb10u>>(type);
}

bool IchigekiHeartUiClose::oneShot_() {
    constexpr u32 kIchigekiHeartScreen = 0x24;
    auto* screen =
        dynamicCastUiScreen<void, 0x10486fe4u, 0x10486fe8u, 0x1000eb70u>(kIchigekiHeartScreen);
    if (screen != nullptr)
        detail::vcallAt<void>(screen, 0x0c, 0x34, -1);
    return true;
}

BOTW_EXPORT(0x0207fad0, &constructAction<IchigekiHeartUiClose, 0x1000eb94u>);
BOTW_EXPORT(0x0207fb34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207ff3c, &IchigekiHeartUiClose::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207fb88, &IchigekiHeartUiClose::oneShot_);

} // namespace uking::action
