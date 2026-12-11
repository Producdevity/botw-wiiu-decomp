// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonRotateTag4WaterApp : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mLv0_s{};
    gptr<const be<f32>> mLv1_s{};
    gptr<const be<f32>> mLv2_s{};
    gptr<const be<f32>> mLv3_s{};
    gptr<const be<f32>> mLv4_s{};
    gptr<const be<f32>> mLv5_s{};
    gptr<const be<f32>> mLv6_s{};
    gptr<const be<f32>> mLv7_s{};
    gptr<const be<f32>> mLv8_s{};
    gptr<const be<f32>> mLv9_s{};
    gptr<be<f32>> mTargetRad_a{};
    gptr<be<f32>> mTargetRadMax_a{};
    gptr<be<f32>> mTargetRadMin_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv0_s, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv1_s, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv2_s, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv3_s, 0x2c);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv4_s, 0x30);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv5_s, 0x34);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv6_s, 0x38);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv7_s, 0x3c);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv8_s, 0x40);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mLv9_s, 0x44);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mTargetRad_a, 0x48);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mTargetRadMax_a, 0x4c);
        BOTW_CHECK_OFFSET(DungeonRotateTag4WaterApp, mTargetRadMin_a, 0x50);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTag4WaterApp, 0x54);

} // namespace uking::ai
