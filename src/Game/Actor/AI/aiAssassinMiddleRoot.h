// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinMiddleRoot : public ksys::act::ai::Ai {
  public:
    static AssassinMiddleRoot* construct(AssassinMiddleRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<s32>> mPodModelUnitIdx_s{};
    sead::SafeString mPodNodeName_s{};
    sead::SafeString mMagicUsePartsName_s{};
    gptr<const sead::Vector3f> mSheathOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleRoot, mPodModelUnitIdx_s, 0x130);
        BOTW_CHECK_OFFSET(AssassinMiddleRoot, mPodNodeName_s, 0x134);
        BOTW_CHECK_OFFSET(AssassinMiddleRoot, mMagicUsePartsName_s, 0x13c);
        BOTW_CHECK_OFFSET(AssassinMiddleRoot, mSheathOffset_s, 0x144);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleRoot, 0x148);

} // namespace uking::ai
