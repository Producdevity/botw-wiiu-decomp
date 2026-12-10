// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventUpdateMiniGameBestScore.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventUpdateMiniGameBestScore::loadParams_() { getDynamicParam(&mType_d, "Type"); }

bool EventUpdateMiniGameBestScore::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885b8u, 0x104885bcu, 0x100441e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100441d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100441c0u>>(type);
}

bool EventUpdateMiniGameBestScore::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mType_d), 0x0);
    if (val_1 != 0u) {
        return true;
    }
    botw::abi::call<void>(0x021c65e4u, this);
    return true;
}

BOTW_EXPORT(0x021c6644, &EventUpdateMiniGameBestScore::oneShot_);
BOTW_EXPORT(0x021c6524, &constructAction<EventUpdateMiniGameBestScore, 0x10044200u>);
BOTW_EXPORT(0x021c6590, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c6680, &EventUpdateMiniGameBestScore::loadParams_);
BOTW_EXPORT(0x021c6aa0, &EventUpdateMiniGameBestScore::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
