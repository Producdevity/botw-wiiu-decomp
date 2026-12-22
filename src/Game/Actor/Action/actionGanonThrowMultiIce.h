// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonThrowMultiIce : public ksys::act::ai::Action {
  public:
    static GanonThrowMultiIce* construct(GanonThrowMultiIce* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x78);
    gptr<const be<s32>> mThrowNumAtSameTiming_s{};
    sead::SafeString mThrowPartsName1_d{};
    sead::SafeString mThrowPartsName2_d{};
    sead::SafeString mThrowPartsName3_d{};
    sead::SafeString mThrowPartsName4_d{};
    sead::SafeString mThrowPartsName5_d{};
    sead::SafeString mThrowPartsName6_d{};
    sead::SafeString mThrowPartsName7_d{};
    sead::SafeString mThrowPartsName8_d{};
    be<s32> mIcePhase{};
    be<s32> mIceCount{};
    be<bool> mIsThrowing{};
    BOTW_PAD(0xd5, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mThrowNumAtSameTiming_s, 0x88);
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mThrowPartsName1_d, 0x8c);
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mThrowPartsName8_d, 0xc4);
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mIcePhase, 0xcc);
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mIceCount, 0xd0);
        BOTW_CHECK_OFFSET(GanonThrowMultiIce, mIsThrowing, 0xd4);
    }
};
BOTW_CHECK_SIZE(GanonThrowMultiIce, 0xd8);

} // namespace uking::action
