// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRailMove.h"

namespace uking::action {

bool RailMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1bcu, 0x1048a1b8u, 0x10091424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487ea4u, 0x10487ea0u, 0x10091414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100913f4u>>(type);
}

bool RailMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215d16cu, this, heap);
}
void RailMove::calc_() { botw::abi::tail_call<void>(0x0215d1f4u, this); }
void RailMove::leave_() { botw::abi::tail_call<void>(0x0215d3c8u, this); }

void RailMove::loadParams_() {
    botw::abi::call<void>(0x0215d3ccu, this);
    getDynamicParam(&mRailName_d, "RailName");
}

BOTW_EXPORT(0x0236d9ec, &RailMove::loadParams_);
BOTW_EXPORT(0x0236d8b8, &RailMove::init_);
BOTW_EXPORT(0x0236d9e4, &RailMove::calc_);
BOTW_EXPORT(0x0236d9e8, &RailMove::leave_);
BOTW_EXPORT(0x0236d864, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215d118u>);
BOTW_EXPORT(0x0236df74, &RailMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
