// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmLevelFlyMove : public ksys::act::ai::Action {
  public:
    static SwarmLevelFlyMove* construct(SwarmLevelFlyMove* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc4);
    gptr<const be<s32>> mIgnoreSensorTime_s{};
    gptr<const be<f32>> mSubAccRateMin_s{};
    gptr<const be<f32>> mSubAccRateMax_s{};
    gptr<const be<f32>> mMaterialAnimFrame_s{};
    sead::SafeString mMaterialAnimName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmLevelFlyMove, mIgnoreSensorTime_s, 0xd4);
        BOTW_CHECK_OFFSET(SwarmLevelFlyMove, mSubAccRateMin_s, 0xd8);
        BOTW_CHECK_OFFSET(SwarmLevelFlyMove, mSubAccRateMax_s, 0xdc);
        BOTW_CHECK_OFFSET(SwarmLevelFlyMove, mMaterialAnimFrame_s, 0xe0);
        BOTW_CHECK_OFFSET(SwarmLevelFlyMove, mMaterialAnimName_s, 0xe4);
    }
};
BOTW_CHECK_SIZE(SwarmLevelFlyMove, 0xec);

} // namespace uking::action
