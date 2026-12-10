// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDrivenToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void MoveByAnimeDrivenToTarget::loadParams_() {
    botw::abi::call<void>(0x022fac6cu, this); // base::loadParams_
    getStaticParam(&mAnimRotateMax_s, "AnimRotateMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool MoveByAnimeDrivenToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b00u, 0x10489afcu, 0x1007d3f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007d3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d3c0u>>(type);
}

bool MoveByAnimeDrivenToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022fa484u, this, heap);
}
void MoveByAnimeDrivenToTarget::leave_() { botw::abi::tail_call<void>(0x022fac4cu, this); }

void MoveByAnimeDrivenToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022fa48cu, this);
    botw::abi::call<void>(0x02000d8cu, detail::fieldPtr(this, 0x34), 0.0f);
}

BOTW_EXPORT(0x022fbb84, &MoveByAnimeDrivenToTarget::enter_);
BOTW_EXPORT(0x022fbb80, &MoveByAnimeDrivenToTarget::init_);
BOTW_EXPORT(0x022fc168, &MoveByAnimeDrivenToTarget::leave_);
BOTW_EXPORT(0x022fc16c, &MoveByAnimeDrivenToTarget::loadParams_);

BOTW_EXPORT(0x022fc5ec, &MoveByAnimeDrivenToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
