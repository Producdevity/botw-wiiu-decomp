// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/AI/aiRootAi.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"

namespace ksys::act::ai {

namespace {

const res::AIProgram& getAIProgram(const Behavior& behavior) {
    return *behavior.mActor->getParam()->getRes().mAIProgram;
}

const res::AIProgram::BehaviorDef& getDef(const Behavior& behavior) {
    const auto idx = static_cast<s16>(static_cast<u16>(behavior.mDefIdx));
    return getAIProgram(behavior).getBehaviors()[static_cast<u32>(static_cast<s32>(idx))];
}

} // namespace

s32 Behavior::getCalcTiming() const { return getDef(*this).mCalcTiming; }

bool Behavior::isNoStop() const { return getDef(*this).mNoStop != 0; }

bool Behavior::getStaticParam(gptr<const be<s32>>* value, const sead::SafeString& key) const {
    return getAIProgram(*this).getSInstParam(value, getDef(*this), key);
}

bool Behavior::getMapUnitParam(gptr<const be<s32>>* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getMapUnitParam(value, key);
}

bool Behavior::getAITreeVariable(gptr<be<s32>>* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

bool Behavior::getAITreeVariable(gptr<be<bool>>* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

bool Behavior::getAITreeVariable(gptr<gptr<void>>* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

bool Behavior::onSet(gptr<Behavior>* active_list, gptr<Behavior>* pending_list) {
    if (mSetCount != 0) {
        ++mSetCount;
        return false;
    }
    mNextActive = *active_list;
    *active_list = this;
    ++mSetCount;
    updatePendingState(pending_list);
    return true;
}

Behavior* Behavior::processPendingLeave() {
    if (mPendingState == PendingState::Leave) {
        callVirtual(kLeaveOffset);
        mPendingState = PendingState::None;
    }
    return mNextPending;
}

Behavior* Behavior::processPendingEnter() {
    if (mPendingState == PendingState::Enter)
        callVirtual(kEnterOffset);
    mPendingState = PendingState::None;
    return mNextPending;
}

void Behavior::notifyChangeChild() {
    if (mPendingState == PendingState::None || mPendingState == PendingState::Cancelled)
        callVirtual(kOnChangeChildOffset);
}

void Behavior::updatePendingState(gptr<Behavior>* pending_list) {
    const bool is_set = mSetCount != 0;
    switch (mPendingState) {
    case PendingState::None:
        if (!mNextPending) {
            mNextPending = *pending_list;
            *pending_list = this;
        }
        [[fallthrough]];
    case PendingState::Cancelled:
        mPendingState = is_set ? PendingState::Enter : PendingState::Leave;
        break;
    case PendingState::Enter:
        if (!is_set)
            mPendingState = PendingState::Cancelled;
        break;
    case PendingState::Leave:
        if (is_set)
            mPendingState = PendingState::Cancelled;
        break;
    default:
        mPendingState = PendingState::Cancelled;
        break;
    }
}

BOTW_EXPORT_OVERLOAD(0x030ff774,
                     bool (Behavior::*)(gptr<const be<s32>>*, const sead::SafeString&) const,
                     &Behavior::getStaticParam);
BOTW_EXPORT(0x030ff84c, &Behavior::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x030ff89c, bool (Behavior::*)(gptr<be<s32>>*, const sead::SafeString&) const,
                     &Behavior::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ff8e4, bool (Behavior::*)(gptr<be<bool>>*, const sead::SafeString&) const,
                     &Behavior::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ff92c,
                     bool (Behavior::*)(gptr<gptr<void>>*, const sead::SafeString&) const,
                     &Behavior::getAITreeVariable);
BOTW_EXPORT(0x030ff974, &Behavior::notifyChangeChild);
BOTW_EXPORT(0x030ffa88, &Behavior::getCalcTiming);
BOTW_EXPORT(0x030ffab8, &Behavior::isNoStop);
BOTW_EXPORT(0x030ffaf0, &Behavior::processPendingLeave);
BOTW_EXPORT(0x030ffb44, &Behavior::processPendingEnter);
BOTW_EXPORT(0x030ffb98, &Behavior::updatePendingState);
BOTW_EXPORT(0x030ffc20, &Behavior::onSet);

} // namespace ksys::act::ai
