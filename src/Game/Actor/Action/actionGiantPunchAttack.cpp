// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantPunchAttack.h"

namespace uking::action {

bool GiantPunchAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489158u, 0x1048915cu, 0x10065114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x10065104u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100650f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100650e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100650d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100650c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100650b4u>>(type);
}

bool GiantPunchAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02367be0u, this, heap);
}
void GiantPunchAttack::leave_() { botw::abi::tail_call<void>(0x02367fdcu, this); }

void GiantPunchAttack::loadParams_() {
    botw::abi::call<void>(0x0236801cu, this);
    getStaticParam(&mCoBodyName_s, "CoBodyName");
}

BOTW_EXPORT(0x0225f038, &GiantPunchAttack::loadParams_);
BOTW_EXPORT(0x0225efbc, &GiantPunchAttack::init_);
BOTW_EXPORT(0x0225f034, &GiantPunchAttack::leave_);
BOTW_EXPORT(0x0225ef68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02367b30u>);
BOTW_EXPORT(0x0225f248, &GiantPunchAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
