// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffViewWait.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void OnCliffViewWait::loadParams_() {
    botw::abi::call<void>(0x0295f99cu, this); // base::loadParams_
    getMapUnitParam(&mOnCliffTurn_m, "OnCliffTurn");
}

bool OnCliffViewWait::init_(sead::Heap* heap) { return true; }

void OnCliffViewWait::leave_() {}

bool OnCliffViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf80u, 0x1048cf7cu, 0x10135778u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x10135768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135748u>>(type);
}

BOTW_EXPORT(0x027e2f5c, &OnCliffViewWait::loadParams_);

BOTW_EXPORT(0x027e2ef4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e2f48, &OnCliffViewWait::init_);
BOTW_EXPORT(0x027e2f58, &OnCliffViewWait::leave_);
BOTW_EXPORT(0x027e32e4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e341c, &OnCliffViewWait::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027e2e88, (&constructAiZero<OnCliffViewWait, 0x0295f56cu, 0x101357a8u, 0x4u>));

} // namespace uking::ai
