// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoNoAnimDrivenTurn.h"

namespace uking::action {

bool DemoNoAnimDrivenTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e60u, 0x10487e64u, 0x1003094cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1003093cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003092cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003091cu>>(type);
}

bool DemoNoAnimDrivenTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02226ed0u, this, heap);
}
void DemoNoAnimDrivenTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02226ed8u, this, params);
}
void DemoNoAnimDrivenTurn::calc_() { botw::abi::tail_call<void>(0x02227334u, this); }
void DemoNoAnimDrivenTurn::leave_() { botw::abi::tail_call<void>(0x022275acu, this); }

void DemoNoAnimDrivenTurn::loadParams_() {
    botw::abi::call<void>(0x022275ccu, this);
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

BOTW_EXPORT(0x0215956c, &DemoNoAnimDrivenTurn::loadParams_);
BOTW_EXPORT(0x0215955c, &DemoNoAnimDrivenTurn::init_);
BOTW_EXPORT(0x02159560, &DemoNoAnimDrivenTurn::enter_);
BOTW_EXPORT(0x02159564, &DemoNoAnimDrivenTurn::calc_);
BOTW_EXPORT(0x02159568, &DemoNoAnimDrivenTurn::leave_);
BOTW_EXPORT(0x02159508, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02226e7cu>);
BOTW_EXPORT(0x0215a0dc, &DemoNoAnimDrivenTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
