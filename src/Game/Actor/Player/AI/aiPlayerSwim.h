// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerSwim : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool tryGrabLadder();
    bool tryContextAction();
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCatchHeightL_s{};
    gptr<const be<f32>> mCatchHeightH_s{};
    gptr<const be<f32>> mEnableHeight_s{};
    be<u8> mSwimStateFlag{};
    be<u8> mDeepSwimFlag{};
    BOTW_PAD(0x2e, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSwim, mCatchHeightL_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerSwim, mCatchHeightH_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerSwim, mEnableHeight_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerSwim, mSwimStateFlag, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayerSwim, 0x30);

} // namespace uking::ai
