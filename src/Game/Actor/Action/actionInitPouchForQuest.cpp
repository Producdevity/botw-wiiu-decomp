// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInitPouchForQuest.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool InitPouchForQuest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489690u, 0x10489694u, 0x100722c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100722b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100722a8u>>(type);
}

bool InitPouchForQuest::oneShot_() {
    botw::abi::call<void>(0x0307dea4u, this);
    return true;
}

BOTW_EXPORT(0x022ab1c8, &InitPouchForQuest::oneShot_);
BOTW_EXPORT(0x022ab110, &constructAction<InitPouchForQuest, 0x100722ecu>);
BOTW_EXPORT(0x022ab174, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ab4b0, &InitPouchForQuest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
