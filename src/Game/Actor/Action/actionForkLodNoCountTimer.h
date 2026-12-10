// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLodNoCountTimer : public ksys::act::ai::Action {
  public:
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mWaitFrameRand_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mCamDist_s, 0x20);
        BOTW_CHECK_OFFSET(ForkLodNoCountTimer, mIsTrgStart_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkLodNoCountTimer, 0x28);

} // namespace uking::action
