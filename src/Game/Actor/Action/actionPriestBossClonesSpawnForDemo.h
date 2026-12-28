// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossClonesSpawnForDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mDurationFrame_d{};
    gptr<be<s32>> mDecelerationFrame_d{};
    sead::SafeString mASName_d{};
    gptr<sead::Vector3f> mOffset_d{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    be<s32> mCloneIndex{};
    be<s32> mDelayCounter{};
    be<f32> mDelayTimer{};
    be<f32> mMoveTimer{};
    sead::Vector3f mMoveDir{};
    be<f32> mBaseSpeed{};
    be<f32> mCurSpeed{};
    be<f32> mDecelProgress{};
    BOTW_PAD(0x50, 0x0c);
    be<u8> mPendingAS{};
    BOTW_PAD(0x5d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDurationFrame_d, 0x10);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDecelerationFrame_d, 0x14);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mASName_d, 0x18);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mOffset_d, 0x20);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mPriestBossMetaAIUnit_a, 0x24);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mCloneIndex, 0x28);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDelayCounter, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDelayTimer, 0x30);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mMoveTimer, 0x34);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mMoveDir, 0x38);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mBaseSpeed, 0x44);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mCurSpeed, 0x48);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDecelProgress, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mPendingAS, 0x5c);
    }
};
BOTW_CHECK_SIZE(PriestBossClonesSpawnForDemo, 0x60);

} // namespace uking::action
