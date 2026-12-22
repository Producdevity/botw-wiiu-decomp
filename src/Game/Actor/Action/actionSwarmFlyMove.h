// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmFlyMove : public ksys::act::ai::Action {
  public:
    static SwarmFlyMove* construct(SwarmFlyMove* self, const InitArg* arg);

    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x7c);
    gptr<const be<s32>> mIgnoreSensorTime_s{};
    gptr<const be<f32>> mSubAccRateMin_s{};
    gptr<const be<f32>> mSubAccRateMax_s{};
    gptr<const be<f32>> mMaterialAnimFrame_s{};
    sead::SafeString mMaterialAnimName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmFlyMove, mIgnoreSensorTime_s, 0x8c);
        BOTW_CHECK_OFFSET(SwarmFlyMove, mSubAccRateMin_s, 0x90);
        BOTW_CHECK_OFFSET(SwarmFlyMove, mSubAccRateMax_s, 0x94);
        BOTW_CHECK_OFFSET(SwarmFlyMove, mMaterialAnimFrame_s, 0x98);
        BOTW_CHECK_OFFSET(SwarmFlyMove, mMaterialAnimName_s, 0x9c);
    }
};
BOTW_CHECK_SIZE(SwarmFlyMove, 0xa4);

} // namespace uking::action
