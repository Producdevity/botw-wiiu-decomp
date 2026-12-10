// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIgniteThreeActorAttack.h"

namespace uking::action {

bool IgniteThreeActorAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489634u, 0x10489630u, 0x100710c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100710b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100710a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10071090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10071080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071060u>>(type);
}

void IgniteThreeActorAttack::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void IgniteThreeActorAttack::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
    getDynamicParam(&mIgniteHandle2_d, "IgniteHandle2");
    getDynamicParam(&mIgniteHandle3_d, "IgniteHandle3");
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
}

BOTW_EXPORT(0x022a4394, &IgniteThreeActorAttack::loadParams_);
BOTW_EXPORT(0x022a4390, &IgniteThreeActorAttack::leave_);
BOTW_EXPORT(0x022a4ac4, &IgniteThreeActorAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
