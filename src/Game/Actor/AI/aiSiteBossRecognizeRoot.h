// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossRecognizeRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mIgnoreWaprDistMax_s{};
    gptr<const be<bool>> mIsCheckChildDevice_s{};
    gptr<const be<bool>> mIgnoreWarpDistRetFromDamage_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossRecognizeRoot, mIgnoreWaprDistMax_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossRecognizeRoot, mIsCheckChildDevice_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossRecognizeRoot, mIgnoreWarpDistRetFromDamage_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossRecognizeRoot, mChaseDist_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossRecognizeRoot, mChaseDistOffset_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(SiteBossRecognizeRoot, 0x50);

} // namespace uking::ai
