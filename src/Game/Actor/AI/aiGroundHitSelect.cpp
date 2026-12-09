// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGroundHitSelect.h"

namespace uking::ai {

bool GroundHitSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c314u, 0x1048c318u, 0x10105694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10105684u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10105674u>>(type);
}

bool GroundHitSelect::init_(sead::Heap* heap) { return true; }

void GroundHitSelect::leave_() {}

void GroundHitSelect::loadParams_() {
    getStaticParam(&mIsActionEndEnd_s, "IsActionEndEnd");
    getStaticParam(&mIsEnterCheck_s, "IsEnterCheck");
}

BOTW_EXPORT(0x026709e8, &GroundHitSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02670568, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026705bc, &GroundHitSelect::init_);
BOTW_EXPORT(0x02670aa4, &GroundHitSelect::leave_);
BOTW_EXPORT(0x026708a0, &GroundHitSelect::loadParams_);

} // namespace uking::ai
