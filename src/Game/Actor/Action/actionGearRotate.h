// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/linkHandle.h"

namespace uking::action {

class GearRotate : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mStopCheckSpdRate_s{};
    gptr<const be<f32>> mCheckSpdIdlingRate_s{};
    gptr<const be<bool>> mIsReverse_s{};
    gptr<const be<bool>> mIsTwoWayGear_s{};
    gptr<const be<s32>> mDgnRotDir_m{};
    gptr<const be<f32>> mRotateSpeed_m{};
    u8 mPad28[0x20]{};
    gptr<actor::LinkHandle> mSound{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GearRotate, mStopCheckSpdRate_s, 0x10);
        BOTW_CHECK_OFFSET(GearRotate, mCheckSpdIdlingRate_s, 0x14);
        BOTW_CHECK_OFFSET(GearRotate, mIsReverse_s, 0x18);
        BOTW_CHECK_OFFSET(GearRotate, mIsTwoWayGear_s, 0x1c);
        BOTW_CHECK_OFFSET(GearRotate, mDgnRotDir_m, 0x20);
        BOTW_CHECK_OFFSET(GearRotate, mRotateSpeed_m, 0x24);
        BOTW_CHECK_OFFSET(GearRotate, mSound, 0x48);
    }
};
BOTW_CHECK_SIZE(GearRotate, 0x4c);

} // namespace uking::action
