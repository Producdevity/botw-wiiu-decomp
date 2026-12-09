// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelTackleMove.h"

namespace uking::ai {

bool LynelTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb7cu, 0x1048cb78u, 0x10124514u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101244f4u>>(type);
}

bool LynelTackleMove::init_(sead::Heap* heap) { return true; }

void LynelTackleMove::leave_() { botw::abi::tail_call<void>(0x02753db4u, this); }

void LynelTackleMove::loadParams_() {
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mCloseEndAngle_s, "CloseEndAngle");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelTackleMove::isChangeable() const { return false; }

BOTW_EXPORT(0x02754788, &LynelTackleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02753238, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275328c, &LynelTackleMove::init_);
BOTW_EXPORT(0x02753eb8, &LynelTackleMove::leave_);
BOTW_EXPORT(0x02753ebc, &LynelTackleMove::loadParams_);

BOTW_EXPORT(0x02754844, &LynelTackleMove::isChangeable);

} // namespace uking::ai
