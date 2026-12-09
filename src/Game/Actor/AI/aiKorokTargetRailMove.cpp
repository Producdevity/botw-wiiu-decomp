// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokTargetRailMove.h"

namespace uking::ai {

bool KorokTargetRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c820u, 0x1048c81cu, 0x101190e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c710u, 0x1048c714u, 0x101190d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101190c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101190b0u>>(type);
}

bool KorokTargetRailMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x026ee374u, this, heap);
}

void KorokTargetRailMove::loadParams_() {
    botw::abi::call<void>(0x026ef164u, this); // base::loadParams_
    getStaticParam(&mRotSpd_s, "RotSpd");
    getMapUnitParam(&mKorokTargetAppearFrame_m, "KorokTargetAppearFrame");
    getMapUnitParam(&mKorokTargetVanishFrame_m, "KorokTargetVanishFrame");
    getMapUnitParam(&mIsNoAppearEffect_m, "IsNoAppearEffect");
}

BOTW_EXPORT(0x026f2e3c, &KorokTargetRailMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026f1f28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026ee320u>);
BOTW_EXPORT(0x026f1f7c, &KorokTargetRailMove::init_);
BOTW_EXPORT(0x026f2ab8, &KorokTargetRailMove::loadParams_);

} // namespace uking::ai
