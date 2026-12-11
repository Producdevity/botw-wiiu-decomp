// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLodNoCountTimer : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWaitFrame_s{};
    gptr<const be<s32>> mWaitFrameRand_s{};
    gptr<const be<f32>> mCamDist_s{};
    gptr<const be<bool>> mIsTrgStart_s{};
    be<s32> mState{};
    u8 mStatePad2[0x04]{};
    be<f32> mWaitFrames{};
    be<f32> mCamDist{};
    be<s32> mWaitFrameMin{};
    be<s32> mWaitFrameMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrameRand_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mCamDist_s, 0x20);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mIsTrgStart_s, 0x24);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mState, 0x28);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrames, 0x30);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mCamDist, 0x34);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrameMin, 0x38);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrameMax, 0x3c);
    }
};
BOTW_CHECK_SIZE(ForkLodNoCountTimer, 0x40);

} // namespace uking::action
