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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDurationFrame_d, 0x10);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mDecelerationFrame_d, 0x14);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mASName_d, 0x18);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mOffset_d, 0x20);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawnForDemo, mPriestBossMetaAIUnit_a, 0x24);
    }
};
BOTW_CHECK_SIZE(PriestBossClonesSpawnForDemo, 0x28);

} // namespace uking::action
