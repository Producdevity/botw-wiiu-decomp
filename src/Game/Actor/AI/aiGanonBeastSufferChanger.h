// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBeastSufferChanger : public ksys::act::ai::Ai {
  public:
    static GanonBeastSufferChanger* construct(GanonBeastSufferChanger* self, const InitArg* arg);
    static void destroy(GanonBeastSufferChanger* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<be<s32>> mSufferChangeStopCounter_a{};
    gptr<be<bool>> mIsWeakPointAppearMode_a{};
    gptr<be<bool>> mInBeastGanonVoiceSequence_a{};
    gptr<void> mSimpleDialogUnit_a{};
    gptr<const be<s32>> mWeakPoint1Time_s{};
    gptr<const be<s32>> mWeakPoint2Time_s{};
    gptr<const be<s32>> mWeakPoint3Time_s{};
    gptr<const be<s32>> mWeakPoint4Time_s{};
    gptr<const be<s32>> mCloseOption_s{};
    gptr<const be<s32>> mTimer_s{};
    sead::SafeString mmstxtName_s{};
    sead::SafeString mlabelName_s{};
    sead::SafeString mlabelName2_s{};
    sead::SafeString mlabelName3_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mSufferChangeStopCounter_a, 0x20);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mIsWeakPointAppearMode_a, 0x24);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mInBeastGanonVoiceSequence_a, 0x28);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mSimpleDialogUnit_a, 0x2c);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mWeakPoint1Time_s, 0x30);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mWeakPoint2Time_s, 0x34);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mWeakPoint3Time_s, 0x38);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mWeakPoint4Time_s, 0x3c);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mCloseOption_s, 0x40);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mTimer_s, 0x44);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mmstxtName_s, 0x48);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mlabelName_s, 0x50);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mlabelName2_s, 0x58);
        BOTW_CHECK_OFFSET(GanonBeastSufferChanger, mlabelName3_s, 0x60);
    }
};
BOTW_CHECK_SIZE(GanonBeastSufferChanger, 0x68);

} // namespace uking::ai
