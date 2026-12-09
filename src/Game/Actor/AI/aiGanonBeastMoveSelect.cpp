// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeastMoveSelect.h"

namespace uking::ai {

bool GanonBeastMoveSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c110u, 0x1048c10cu, 0x100fc770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fc760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fc750u>>(type);
}

bool GanonBeastMoveSelect::init_(sead::Heap* heap) { return true; }

void GanonBeastMoveSelect::leave_() {}

void GanonBeastMoveSelect::loadParams_() {
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mIsMoveFinishEnd_s, "IsMoveFinishEnd");
    getStaticParam(&mCentralPoint_s, "CentralPoint");
    getStaticParam(&mFrontOffset_s, "FrontOffset");
    getStaticParam(&mWallDist_s, "WallDist");
}

BOTW_EXPORT(0x02637548, &GanonBeastMoveSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02636bec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02636c40, &GanonBeastMoveSelect::init_);
BOTW_EXPORT(0x02637368, &GanonBeastMoveSelect::leave_);
BOTW_EXPORT(0x0263736c, &GanonBeastMoveSelect::loadParams_);

} // namespace uking::ai
