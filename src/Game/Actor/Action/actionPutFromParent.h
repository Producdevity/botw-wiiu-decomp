// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PutFromParent : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTimer_s{};
    sead::SafeString mHoldOffXLinkKey_s{};
    u8 mParentLink[0x80]{};
    be<f32> mSavedParam9c{};
    be<f32> mSavedParamA0{};
    be<f32> mSavedParamA4{};
    be<f32> mRotSpeed{};
    u8 mFlagAc{};
    BOTW_PAD(0xad, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PutFromParent, mTimer_s, 0x10);
        BOTW_CHECK_OFFSET(PutFromParent, mHoldOffXLinkKey_s, 0x14);
        BOTW_CHECK_OFFSET(PutFromParent, mParentLink, 0x1c);
        BOTW_CHECK_OFFSET(PutFromParent, mSavedParam9c, 0x9c);
        BOTW_CHECK_OFFSET(PutFromParent, mSavedParamA0, 0xa0);
        BOTW_CHECK_OFFSET(PutFromParent, mSavedParamA4, 0xa4);
        BOTW_CHECK_OFFSET(PutFromParent, mRotSpeed, 0xa8);
        BOTW_CHECK_OFFSET(PutFromParent, mFlagAc, 0xac);
    }
};
BOTW_CHECK_SIZE(PutFromParent, 0xb0);

} // namespace uking::action
