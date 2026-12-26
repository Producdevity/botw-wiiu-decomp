// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqIfElseAction.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SeqIfElseAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d940u, 0x1048d944u, 0x1014fbd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014fbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014fbb8u>>(type);
}

bool SeqIfElseAction::init_(sead::Heap* heap) { return true; }

void SeqIfElseAction::leave_() {}

void SeqIfElseAction::loadParams_() { getStaticParam(&mFailType_s, "FailType"); }

bool SeqIfElseAction::isFinished() const {
    const u32 fail_type = static_cast<u32>(static_cast<s32>(*rawPtr(mFailType_s)));
    if (fail_type == 1u) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1014fc28u>(""))) {
            auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
            return aiIsChildFinished(child);
        }
        return false;
    }
    if (fail_type == 2u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1014fc34u>(""))) {
            auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
            return aiIsChildFinished(child) || aiIsChildFailed(child);
        }
        return false;
    }
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1014fc28u>(""))) {
        auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
        return aiIsChildFinished(child) || aiIsChildFailed(child);
    }
    return false;
}

bool SeqIfElseAction::isFailed() const {
    enum FailType : s32 { FailType_LaterAction = 1, FailType_FirstActionFailed = 2 };
    constexpr u32 kFirstAction = 0x1014fc50u;
    constexpr u32 kFirstActionFailed = 0x1014fc40u;
    switch (*mFailType_s) {
    case FailType_LaterAction:
        return !isCurrentChild(*this, kFirstAction) &&
               vcallSelf<u32, 0x24u>(vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this)) !=
                   0u;
    case FailType_FirstActionFailed: {
        if (!isCurrentChild(*this, kFirstActionFailed))
            return false;
        const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
        return vcallSelf<u32, 0x2cu>(child) != 0u || vcallSelf<u32, 0x24u>(child) != 0u;
    }
    default:
        return false;
    }
}

BOTW_EXPORT(0x028920f8, &SeqIfElseAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02891b50, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02891ba4, &SeqIfElseAction::init_);
BOTW_EXPORT(0x02891ce0, &SeqIfElseAction::leave_);
BOTW_EXPORT(0x02891ce4, &SeqIfElseAction::loadParams_);
BOTW_EXPORT(0x02891d24, &SeqIfElseAction::isFinished);

BOTW_EXPORT(0x02891ae4, (&constructAiZero<SeqIfElseAction, kAiCtor, 0x1014fc64u>));
BOTW_EXPORT(0x02891ef4, &SeqIfElseAction::isFailed);

} // namespace uking::ai
