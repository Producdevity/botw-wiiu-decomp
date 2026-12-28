// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

struct ActionChoiceDelegate {
    gptr<const void> vtbl{};
    gptr<void> obj{};
    be<s16> thisAdj{};
    be<u16> vtableSlot{};
    be<s32> vtableOffset{};
};
BOTW_CHECK_SIZE(ActionChoiceDelegate, 0x10);

struct ActionChoicePayload {
    be<u32> words[4]{};
};
BOTW_CHECK_SIZE(ActionChoicePayload, 0x10);

struct ActionChoiceInner {
    gptr<ActionChoicePayload> payloadPtr{};
    be<u32> weight{};
    be<u32> field08{};
    be<u32> field0c{};
    ActionChoicePayload payload{};
    BOTW_PAD(0x20, 0x248);
};
BOTW_CHECK_SIZE(ActionChoiceInner, 0x268);

struct ActionChoiceNode {
    ActionChoiceInner inner{};
    ActionChoiceDelegate delegate{};
    be<s32> actionId{};
    be<s32> field27c{};
    be<f32> scoreA{};
    be<f32> scoreB{};
    gptr<ActionChoiceNode> nextLink{};
    gptr<void> prevLink{};
};
BOTW_CHECK_SIZE(ActionChoiceNode, 0x290);
BOTW_CHECK_OFFSET(ActionChoiceNode, delegate, 0x268);
BOTW_CHECK_OFFSET(ActionChoiceNode, actionId, 0x278);
BOTW_CHECK_OFFSET(ActionChoiceNode, field27c, 0x27c);
BOTW_CHECK_OFFSET(ActionChoiceNode, scoreA, 0x280);
BOTW_CHECK_OFFSET(ActionChoiceNode, scoreB, 0x284);
BOTW_CHECK_OFFSET(ActionChoiceNode, nextLink, 0x288);
BOTW_CHECK_OFFSET(ActionChoiceNode, prevLink, 0x28c);

struct ActionChoicePool {
    gptr<void> head{};
    gptr<void> tail{};
    be<s32> count{};
    gptr<ActionChoiceNode> freeHead{};
    gptr<ActionChoiceNode> buffer{};
    be<s32> capacity{};
    be<s32> baseIndex{};
    gptr<const void> vtbl{};
};
BOTW_CHECK_SIZE(ActionChoicePool, 0x20);
BOTW_CHECK_OFFSET(ActionChoicePool, count, 0x08);
BOTW_CHECK_OFFSET(ActionChoicePool, freeHead, 0x0c);
BOTW_CHECK_OFFSET(ActionChoicePool, buffer, 0x10);
BOTW_CHECK_OFFSET(ActionChoicePool, capacity, 0x14);

struct ActionChoiceVtbls {
    u32 defaultVtbl{};
    u32 tempVtbl{};
    u32 finalVtbl{};
};

ActionChoiceNode* addActionChoiceNode(ActionChoicePool* pool, u32 default_vtbl);
void registerActionChoiceNode(ActionChoicePool* pool, void* self, s32 action_id, u16 vtable_slot,
                              const ActionChoiceVtbls& vtbls);

class PriestBossActorNormalMode : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mApproachWarpRate_s{};
    gptr<const be<f32>> mApproachStartDistance_s{};
    gptr<const be<f32>> mLeaveStartDistance_s{};
    gptr<const be<f32>> mLeaveStartTime_s{};
    gptr<const be<f32>> mWaitMinTime_s{};
    gptr<const be<f32>> mWaitMaxTime_s{};
    gptr<const be<f32>> mSecondHalfLifePercent_s{};
    gptr<const be<f32>> mFramesRestrictEarthRelease_s{};
    gptr<const be<f32>> mWarpPosDistFromPlayer_s{};
    gptr<const be<f32>> mStageMarginRateForEarthRelease_s{};
    gptr<const be<bool>> mIsManagedBtlMgr_s{};
    gptr<be<bool>> mFromSyncMode_d{};
    gptr<be<s32>> mEquipWeaponBufIndex_a{};
    gptr<be<bool>> mReturnFromBananaMode_a{};
    be<u32> mField5c{};
    u8 mTimer60[0xc]{};
    std::array<be<u32>, 3> mPos6c{};
    std::array<be<u32>, 3> mPrevPos78{};
    be<f32> mLeaveTimer{};
    be<f32> mField88{};
    be<f32> mField8c{};
    be<s32> mField90{};
    be<u32> mActionCounts[13]{};
    gptr<ActionChoicePool> mActionChoices{};
    be<s32> mPrevAction{};
    be<u32> mState{};
    be<u32> mNextState{};
    be<u32> mFieldD8{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mApproachWarpRate_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mApproachStartDistance_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mLeaveStartDistance_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mLeaveStartTime_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWaitMinTime_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWaitMaxTime_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mSecondHalfLifePercent_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mFramesRestrictEarthRelease_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mWarpPosDistFromPlayer_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mStageMarginRateForEarthRelease_s, 0x48);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mIsManagedBtlMgr_s, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mFromSyncMode_d, 0x50);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mEquipWeaponBufIndex_a, 0x54);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mReturnFromBananaMode_a, 0x58);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mField5c, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mTimer60, 0x60);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mPos6c, 0x6c);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mPrevPos78, 0x78);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mLeaveTimer, 0x84);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mField90, 0x90);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mActionCounts, 0x94);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mActionChoices, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mPrevAction, 0xcc);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mState, 0xd0);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mNextState, 0xd4);
        BOTW_CHECK_OFFSET(PriestBossActorNormalMode, mFieldD8, 0xd8);
    }
};
BOTW_CHECK_SIZE(PriestBossActorNormalMode, 0xdc);

} // namespace uking::ai
