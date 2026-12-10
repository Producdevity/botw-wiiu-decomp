// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgForceDirAerialTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgForceDirAerialTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488910u, 0x1048890cu, 0x1004dd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888a0u, 0x1048889cu, 0x1004dd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004dd20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004dd10u>>(type);
}

bool ForkASTrgForceDirAerialTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021eb570u, this, heap);
}
void ForkASTrgForceDirAerialTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021eb578u, this, params);
}
void ForkASTrgForceDirAerialTurn::calc_() { botw::abi::tail_call<void>(0x021eb93cu, this); }
void ForkASTrgForceDirAerialTurn::leave_() { botw::abi::tail_call<void>(0x021eb970u, this); }

void ForkASTrgForceDirAerialTurn::loadParams_() {
    botw::abi::call<void>(0x021eb974u, this);
    getStaticParam(&mDir_s, "Dir");
}

BOTW_EXPORT(0x021edf74, &ForkASTrgForceDirAerialTurn::loadParams_);
BOTW_EXPORT(0x021edf64, &ForkASTrgForceDirAerialTurn::init_);
BOTW_EXPORT(0x021edf68, &ForkASTrgForceDirAerialTurn::enter_);
BOTW_EXPORT(0x021edf6c, &ForkASTrgForceDirAerialTurn::calc_);
BOTW_EXPORT(0x021edf70, &ForkASTrgForceDirAerialTurn::leave_);
BOTW_EXPORT(0x021edf10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eb51cu>);
BOTW_EXPORT(0x021ee444, &ForkASTrgForceDirAerialTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021edea4,
            &constructActionWithPad<ForkASTrgForceDirAerialTurn, 0x1004dd7cu, 0x021eb45cu, 0x28u>);

} // namespace uking::action
