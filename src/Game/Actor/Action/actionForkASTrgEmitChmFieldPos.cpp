// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgEmitChmFieldPos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgEmitChmFieldPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888dcu, 0x104888e0u, 0x1004d8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x1004d8c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x1004d8b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d8a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d890u>>(type);
}

bool ForkASTrgEmitChmFieldPos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222654cu, this, heap);
}
void ForkASTrgEmitChmFieldPos::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02226550u, this, params);
}
void ForkASTrgEmitChmFieldPos::calc_() { botw::abi::tail_call<void>(0x022265a0u, this); }
void ForkASTrgEmitChmFieldPos::leave_() { botw::abi::tail_call<void>(0x02226640u, this); }

void ForkASTrgEmitChmFieldPos::loadParams_() {
    botw::abi::call<void>(0x02226644u, this);
    getStaticParam(&mOffsetPos_s, "OffsetPos");
}

BOTW_EXPORT(0x021ed3b4, &ForkASTrgEmitChmFieldPos::loadParams_);
BOTW_EXPORT(0x021ed3a4, &ForkASTrgEmitChmFieldPos::init_);
BOTW_EXPORT(0x021ed3a8, &ForkASTrgEmitChmFieldPos::enter_);
BOTW_EXPORT(0x021ed3ac, &ForkASTrgEmitChmFieldPos::calc_);
BOTW_EXPORT(0x021ed3b0, &ForkASTrgEmitChmFieldPos::leave_);
BOTW_EXPORT(0x021ed350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ed5ac, &ForkASTrgEmitChmFieldPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ed2e4,
            &constructActionWithPad<ForkASTrgEmitChmFieldPos, 0x1004d8f4u, 0x0222645cu, 0x4cu>);

} // namespace uking::action
