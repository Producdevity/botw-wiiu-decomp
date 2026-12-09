// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqPursuit.h"

namespace uking::ai {

void SeqPursuit::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mPursuitPer_s, "PursuitPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mPursuitDist_s, "PursuitDist");
    getStaticParam(&mIsEndPursuit_s, "IsEndPursuit");
    getStaticParam(&mIsGuardNoPursuit_s, "IsGuardNoPursuit");
}

bool SeqPursuit::init_(sead::Heap* heap) { return true; }

void SeqPursuit::leave_() {}

bool SeqPursuit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d97cu, 0x1048d978u, 0x101505fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x101505ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101505dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101505ccu>>(type);
}

BOTW_EXPORT(0x02894c3c, &SeqPursuit::loadParams_);

BOTW_EXPORT(0x02894aec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02894b40, &SeqPursuit::init_);
BOTW_EXPORT(0x02894c38, &SeqPursuit::leave_);
BOTW_EXPORT(0x02895140, &SeqPursuit::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
