// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsFireDroneNormal : public ksys::act::ai::Ai {
  public:
    static RemainsFireDroneNormal* construct(RemainsFireDroneNormal* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleAck_(const ksys::MessageAck& ack);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct XLinkHandle {
        gptr<void> mEvent{};
        be<u32> mCreateId{};
    };
    BOTW_CHECK_SIZE(XLinkHandle, 0x8);

    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mLightLengthOffset_s{};
    gptr<const be<bool>> mAdjustRadius_s{};
    gptr<const be<s32>> mSearchLightType_m{};
    gptr<const be<f32>> mLightLength_m{};
    gptr<const be<f32>> mLightRadius_m{};
    gptr<be<f32>> mTargetSpeed_a{};
    BOTW_PAD(0x84, 0xe0);
    u8 mFlag164{};
    u8 mFlag165{};
    u8 mFlag166{};
    u8 mPad167{};
    BOTW_PAD(0x168, 0x4);
    u8 mBoneTop[0x20]{};
    u8 mBoneBottom[0x20]{};
    u8 mBoneSearchlight[0x20]{};
    u8 mBoneBody[0x1c]{};
    XLinkHandle mELinkHandle{};
    XLinkHandle mSLinkHandle1{};
    XLinkHandle mSLinkHandle2{};
    gptr<void> mCallback200{};
    BOTW_PAD(0x204, 0xc);
    be<f32> mVal210{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLengthOffset_s, 0x6c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mAdjustRadius_s, 0x70);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mSearchLightType_m, 0x74);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLength_m, 0x78);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightRadius_m, 0x7c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mTargetSpeed_a, 0x80);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag164, 0x164);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag165, 0x165);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag166, 0x166);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mBoneTop, 0x16c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mBoneBottom, 0x18c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mBoneSearchlight, 0x1ac);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mBoneBody, 0x1cc);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mELinkHandle, 0x1e8);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mSLinkHandle1, 0x1f0);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mSLinkHandle2, 0x1f8);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mCallback200, 0x200);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mVal210, 0x210);
    }
};
BOTW_CHECK_SIZE(RemainsFireDroneNormal, 0x214);

} // namespace uking::ai
