// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackseatKorokWait : public ksys::act::ai::Action {
  public:
    static BackseatKorokWait* construct(BackseatKorokWait* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAppearDist_s{};
    gptr<const be<f32>> mDisappearDist_s{};
    sead::SafeString mWaitASName_s{};
    sead::SafeString mAppearASName_s{};
    sead::SafeString mDisappearASName_s{};
    sead::SafeString mPlacementType_m{};
    u8 mIsDisappeared{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackseatKorokWait, mAppearDist_s, 0x10);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mDisappearDist_s, 0x14);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mWaitASName_s, 0x18);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mAppearASName_s, 0x20);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mDisappearASName_s, 0x28);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mPlacementType_m, 0x30);
        BOTW_CHECK_OFFSET(BackseatKorokWait, mIsDisappeared, 0x38);
    }
};
BOTW_CHECK_SIZE(BackseatKorokWait, 0x3c);

} // namespace uking::action
