// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastAttackerSpecialActionSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LastAttackerSpecialActionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c894u, 0x1048c898u, 0x1011bfd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011bfc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011bfb8u>>(type);
}

bool LastAttackerSpecialActionSelect::init_(sead::Heap* heap) { return true; }

void LastAttackerSpecialActionSelect::leave_() {}

void LastAttackerSpecialActionSelect::loadParams_() {
    getStaticParam(&mIsAngerActorSpecial_s, "IsAngerActorSpecial");
}

bool LastAttackerSpecialActionSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LastAttackerSpecialActionSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02716c4c, &LastAttackerSpecialActionSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027166f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271674c, &LastAttackerSpecialActionSelect::init_);
BOTW_EXPORT(0x02716964, &LastAttackerSpecialActionSelect::leave_);
BOTW_EXPORT(0x02716968, &LastAttackerSpecialActionSelect::loadParams_);

BOTW_EXPORT(0x02716d08, &LastAttackerSpecialActionSelect::isFinished);
BOTW_EXPORT(0x02716d44, &LastAttackerSpecialActionSelect::isFailed);

BOTW_EXPORT(0x0271668c, (&constructAiZero<LastAttackerSpecialActionSelect, kAiCtor, 0x1011c070u>));

} // namespace uking::ai
