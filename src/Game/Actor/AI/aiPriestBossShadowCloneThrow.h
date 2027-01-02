// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossShadowCloneThrow : public ksys::act::ai::Ai {
  public:
    static PriestBossShadowCloneThrow* construct(PriestBossShadowCloneThrow* self,
                                                 const InitArg* arg);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mShadowCloneOffsetY_s{};
    gptr<const be<f32>> mShadowCloneRadius_s{};
    gptr<const be<f32>> mShadowCloneAngleOffset_s{};
    gptr<const be<f32>> mPrepareTimer_s{};
    sead::SafeString mShadowCloneLefeBoneName_s{};
    sead::SafeString mShadowCloneRightBoneName_s{};
    gptr<void> mPriestBossMetaAIUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mShadowCloneOffsetY_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mShadowCloneRadius_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mShadowCloneAngleOffset_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mPrepareTimer_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mShadowCloneLefeBoneName_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mShadowCloneRightBoneName_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossShadowCloneThrow, mPriestBossMetaAIUnit_a, 0x40);
    }
};
BOTW_CHECK_SIZE(PriestBossShadowCloneThrow, 0x44);

} // namespace uking::ai
