// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwitchWheel : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<f32>> mRotateStartRad_s{};
    gptr<const be<f32>> mRotateEndRad_s{};
    gptr<const be<f32>> mReverseEndRad_s{};
    gptr<const be<f32>> mReverseStartRad_s{};
    gptr<const be<bool>> mIsAbleToReverse_s{};
    gptr<const be<s32>> mRotAxis_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchWheel, mRotateStartRad_s, 0x20);
        BOTW_CHECK_OFFSET(SwitchWheel, mRotateEndRad_s, 0x24);
        BOTW_CHECK_OFFSET(SwitchWheel, mReverseEndRad_s, 0x28);
        BOTW_CHECK_OFFSET(SwitchWheel, mReverseStartRad_s, 0x2c);
        BOTW_CHECK_OFFSET(SwitchWheel, mIsAbleToReverse_s, 0x30);
        BOTW_CHECK_OFFSET(SwitchWheel, mRotAxis_m, 0x34);
    }
};
BOTW_CHECK_SIZE(SwitchWheel, 0x38);

} // namespace uking::ai
