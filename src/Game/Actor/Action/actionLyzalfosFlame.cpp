// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLyzalfosFlame.h"

namespace uking::action {

void LyzalfosFlame::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mLengthFrame_s, "LengthFrame");
    getStaticParam(&mAtResetTime_s, "AtResetTime");
    getStaticParam(&mAtChaseFrame_s, "AtChaseFrame");
    getStaticParam(&mBindGrabNodeIdx_s, "BindGrabNodeIdx");
    getStaticParam(&mChaseMax_s, "ChaseMax");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getStaticParam(&mOffsetRot_s, "OffsetRot");
}

bool LyzalfosFlame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a24u, 0x10489a20u, 0x1007b6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1007b6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1007b6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b684u>>(type);
}

BOTW_EXPORT(0x022f18f8, &LyzalfosFlame::loadParams_);

BOTW_EXPORT(0x022f1d14, &LyzalfosFlame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
