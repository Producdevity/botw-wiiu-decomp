// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOneHandActionWithLegTurn.h"

namespace uking::action {

void OneHandActionWithLegTurn::loadParams_() {
    botw::abi::call<void>(0x020f422cu, this); // base::loadParams_
    getStaticParam(&mTraceLRAngleMax_s, "TraceLRAngleMax");
    getStaticParam(&mTraceLRAngleMin_s, "TraceLRAngleMin");
    getStaticParam(&mTraceDistFar_s, "TraceDistFar");
    getStaticParam(&mTraceDistNear_s, "TraceDistNear");
    getStaticParam(&mShoulderBoneName_s, "ShoulderBoneName");
    getStaticParam(&mRotOffsetMin_s, "RotOffsetMin");
    getStaticParam(&mRotOffsetMax_s, "RotOffsetMax");
    getStaticParam(&mBaseTargetPos_s, "BaseTargetPos");
}

bool OneHandActionWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489140u, 0x10489144u, 0x10089dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048778cu, 0x10487790u, 0x10089dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487784u, 0x10487788u, 0x10089db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089d90u>>(type);
}

bool OneHandActionWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020f40ccu, this, heap);
}

BOTW_EXPORT(0x02341e40, &OneHandActionWithLegTurn::init_);
BOTW_EXPORT(0x023420a4, &OneHandActionWithLegTurn::loadParams_);

BOTW_EXPORT(0x023422dc, &OneHandActionWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
