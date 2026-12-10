// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AirOctaMoveBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mAmplitude_s{};
    gptr<const be<f32>> mGoalDistance_s{};
    gptr<const be<bool>> mGoalInSuccessEnd_s{};
    gptr<void> mAirOctaDataMgr_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaMoveBase, mAmplitude_s, 0x10);
        BOTW_CHECK_OFFSET(AirOctaMoveBase, mGoalDistance_s, 0x14);
        BOTW_CHECK_OFFSET(AirOctaMoveBase, mGoalInSuccessEnd_s, 0x18);
        BOTW_CHECK_OFFSET(AirOctaMoveBase, mAirOctaDataMgr_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(AirOctaMoveBase, 0x20);

} // namespace uking::action
