// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqGroundHit.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SeqGroundHit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0f4u, 0x1048c0f8u, 0x1014f740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f730u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f720u>>(type);
}

bool SeqGroundHit::init_(sead::Heap* heap) { return true; }

void SeqGroundHit::leave_() {}

void SeqGroundHit::loadParams_() {
    getStaticParam(&mCheckType_s, "CheckType");
    getStaticParam(&mIsCheckChangeable_s, "IsCheckChangeable");
    getStaticParam(&mIsNoHitEnd_s, "IsNoHitEnd");
}

BOTW_EXPORT(0x02890f7c, &SeqGroundHit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02890bb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02890c0c, &SeqGroundHit::init_);
BOTW_EXPORT(0x02890e28, &SeqGroundHit::leave_);
BOTW_EXPORT(0x02890e2c, &SeqGroundHit::loadParams_);

BOTW_EXPORT(0x02890b2c, (&constructAiZero<SeqGroundHit, kAiCtor, 0x1014f79cu>));

} // namespace uking::ai
