// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildDeviceGaleArrow : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxMoveSpeed_s{};
    gptr<const be<f32>> mRotateSpeedMax_s{};
    gptr<const be<f32>> mRotateAccel_s{};
    gptr<const be<f32>> mRotateOffset_s{};
    gptr<const sead::Vector3f> mCenterOffset_s{};
    gptr<be<s32>> mID_d{};
    gptr<be<f32>> mXRotateAngle_d{};
    gptr<ksys::act::BaseProcLink> mParentActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mMaxMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mRotateSpeedMax_s, 0x14);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mRotateAccel_s, 0x18);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mRotateOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mCenterOffset_s, 0x20);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mID_d, 0x24);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mXRotateAngle_d, 0x28);
        BOTW_CHECK_OFFSET(BowChildDeviceGaleArrow, mParentActor_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(BowChildDeviceGaleArrow, 0x30);

} // namespace uking::action
