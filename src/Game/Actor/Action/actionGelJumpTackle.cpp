// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelJumpTackle.h"

namespace uking::action {

void GelJumpTackle::loadParams_() {
    botw::abi::call<void>(0x022bf6d8u, this); // uking::action::JumpTackle::loadParams_
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mBodyRotSpeed_s, "BodyRotSpeed");
    getStaticParam(&mIsEnableCloth_s, "IsEnableCloth");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

bool GelJumpTackle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048902cu, 0x10489030u, 0x10061dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10061decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061da4u>>(type);
}

bool GelJumpTackle::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022bf118u, this, heap);
}

BOTW_EXPORT(0x022518c0, &GelJumpTackle::init_);
BOTW_EXPORT(0x02251d68, &GelJumpTackle::loadParams_);

BOTW_EXPORT(0x02252100, &GelJumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
