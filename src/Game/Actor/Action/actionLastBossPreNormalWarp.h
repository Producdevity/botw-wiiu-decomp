// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossPreNormalWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPreWarpWaitTime_s{};
    gptr<const be<f32>> mPosReduce_s{};
    gptr<const be<bool>> mIsDeleteEffect_s{};
    sead::SafeString mASName_s{};
    gptr<be<bool>> mIsPartsWarpEffectSync_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mPreWarpWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mPosReduce_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mIsDeleteEffect_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mIsPartsWarpEffectSync_d, 0x24);
    }
};
BOTW_CHECK_SIZE(LastBossPreNormalWarp, 0x28);

} // namespace uking::action
