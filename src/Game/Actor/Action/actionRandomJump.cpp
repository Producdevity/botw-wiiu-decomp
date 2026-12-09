// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRandomJump.h"

namespace uking::action {

bool RandomJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1c4u, 0x1048a1c0u, 0x10091580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091560u>>(type);
}

bool RandomJump::init_(sead::Heap* heap) { return true; }

void RandomJump::loadParams_() {
    getStaticParam(&mAngleLimit_s, "AngleLimit");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMaxOffset_s, "HeightMaxOffset");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMaxOffset_s, "DistanceMaxOffset");
    getStaticParam(&mIsReturnByHitWall_s, "IsReturnByHitWall");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0236ed84, &RandomJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0236ee40, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0236e178, &RandomJump::init_);
BOTW_EXPORT(0x0236eb24, &RandomJump::loadParams_);

} // namespace uking::action
