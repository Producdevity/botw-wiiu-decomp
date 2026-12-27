// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HiddenKorokRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

  protected:
    gptr<const be<f32>> mPainTalkHitSpeed_s{};
    gptr<const be<f32>> mPainTalkDistance_s{};
    gptr<const be<s32>> mKorokEventStartWaitFrame_m{};
    gptr<const be<bool>> mIsAppearCheck_m{};
    sead::SafeString mPlacementType_m{};
    gptr<const be<bool>> mIsHiddenKorokLiftAppear_m{};
    gptr<const be<bool>> mIsInvisibleKorok_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mPainTalkHitSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mPainTalkDistance_s, 0x24);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mKorokEventStartWaitFrame_m, 0x28);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mIsAppearCheck_m, 0x2c);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mPlacementType_m, 0x30);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mIsHiddenKorokLiftAppear_m, 0x38);
        BOTW_CHECK_OFFSET(HiddenKorokRoot, mIsInvisibleKorok_m, 0x3c);
    }
};
BOTW_CHECK_SIZE(HiddenKorokRoot, 0x40);

} // namespace uking::ai
