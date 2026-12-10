// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionViewLevelFlyMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ViewLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048adf8u, 0x1048adf4u, 0x100b6d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048adf0u, 0x1048adecu, 0x100b6d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x100b6d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x100b6d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6d00u>>(type);
}

bool ViewLevelFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0246c710u, this, heap);
}
void ViewLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0246c714u, this, params);
}
void ViewLevelFlyMove::calc_() { botw::abi::tail_call<void>(0x0246c778u, this); }
void ViewLevelFlyMove::leave_() { botw::abi::tail_call<void>(0x0246c848u, this); }

void ViewLevelFlyMove::loadParams_() {
    botw::abi::call<void>(0x0246c84cu, this);
    getDynamicParam(&mAttPos_d, "AttPos");
}

BOTW_EXPORT(0x02445b58, &ViewLevelFlyMove::loadParams_);
BOTW_EXPORT(0x02445b48, &ViewLevelFlyMove::init_);
BOTW_EXPORT(0x02445b4c, &ViewLevelFlyMove::enter_);
BOTW_EXPORT(0x02445b50, &ViewLevelFlyMove::calc_);
BOTW_EXPORT(0x02445b54, &ViewLevelFlyMove::leave_);
BOTW_EXPORT(0x02445af4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0246c6bcu>);
BOTW_EXPORT(0x0244637c, &ViewLevelFlyMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02445a88, &constructActionWithPad<ViewLevelFlyMove, 0x100b6d80u, 0x0246c5f4u, 0xecu>);

} // namespace uking::action
