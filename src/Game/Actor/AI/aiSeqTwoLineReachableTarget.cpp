// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTwoLineReachableTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SeqTwoLineReachableTarget::loadParams_() {
    getStaticParam(&mReachableCheckType1_s, "ReachableCheckType1");
    getStaticParam(&mReachableCheckType2_s, "ReachableCheckType2");
}

bool SeqTwoLineReachableTarget::init_(sead::Heap* heap) { return true; }

void SeqTwoLineReachableTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    vcallSelf<void, 0x114u>(this, params);
}

void SeqTwoLineReachableTarget::leave_() {}

bool SeqTwoLineReachableTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d9c8u, 0x1048d9ccu, 0x101516d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101516c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101516b4u>>(type);
}

BOTW_EXPORT(0x02898f4c, &SeqTwoLineReachableTarget::loadParams_);

BOTW_EXPORT(0x02898c5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02898cb0, &SeqTwoLineReachableTarget::init_);
BOTW_EXPORT(0x02898cb8, &SeqTwoLineReachableTarget::enter_);
BOTW_EXPORT(0x02898f48, &SeqTwoLineReachableTarget::leave_);
BOTW_EXPORT(0x028990c8, &SeqTwoLineReachableTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02898bec, (&constructAiZero<SeqTwoLineReachableTarget, kAiCtor, 0x10151738u>));

} // namespace uking::ai
