// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDominoRoot.h"

namespace uking::ai {

bool DominoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba84u, 0x1048ba80u, 0x100e1e50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1e30u>>(type);
}

bool DominoRoot::init_(sead::Heap* heap) { return true; }

void DominoRoot::leave_() {}

void DominoRoot::loadParams_() {
    getStaticParam(&mPointVelTh_s, "PointVelTh");
    getStaticParam(&mLinearRate_s, "LinearRate");
    getStaticParam(&mAngRate_s, "AngRate");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreWater_s, "IsIgnoreWater");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

BOTW_EXPORT(0x0256b5e4, &DominoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0256a520, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0256a574, &DominoRoot::init_);
BOTW_EXPORT(0x0256b0c4, &DominoRoot::leave_);
BOTW_EXPORT(0x0256b0c8, &DominoRoot::loadParams_);

} // namespace uking::ai
