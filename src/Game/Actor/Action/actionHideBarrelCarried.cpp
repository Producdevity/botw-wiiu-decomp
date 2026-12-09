// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideBarrelCarried.h"

namespace uking::action {

void HideBarrelCarried::loadParams_() {
    botw::abi::call<void>(0x02133554u, this); // uking::action::Carried::loadParams_
    getStaticParam(&mCutLength_s, "CutLength");
}

bool HideBarrelCarried::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893c0u, 0x104893c4u, 0x1006aad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x1006aac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006aab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006aaa4u>>(type);
}

bool HideBarrelCarried::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02132984u, this, heap);
}
void HideBarrelCarried::calc_() { botw::abi::tail_call<void>(0x02132f34u, this); }

BOTW_EXPORT(0x0227a878, &HideBarrelCarried::init_);
BOTW_EXPORT(0x0227a9b0, &HideBarrelCarried::calc_);
BOTW_EXPORT(0x0227aa58, &HideBarrelCarried::loadParams_);

BOTW_EXPORT(0x0227a824, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021329d8u>);
BOTW_EXPORT(0x0227abac, &HideBarrelCarried::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
