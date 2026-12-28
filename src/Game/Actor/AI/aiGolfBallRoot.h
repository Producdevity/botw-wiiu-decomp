// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolfBallRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIntSmashJudgeFrame_s{};
    gptr<const be<s32>> mIntSmashContinueFrame_s{};
    gptr<const be<f32>> mFloatJudgeSmash_s{};
    gptr<const be<f32>> mFloatJudgeStop_s{};
    be<f32> mField30{};
    be<f32> mField34{};
    be<f32> mField38{};
    u8 mField3c{};
    u8 mField3d{};
    BOTW_PAD(0x3e, 0x2);
    be<u32> mField40{};
    u8 mField44{};
    BOTW_PAD(0x45, 0x3);
    be<u32> mField48{};
    be<f32> mField4c{};
    be<f32> mField50{};
    be<f32> mField54{};
    u8 mField58[0x48]{};
    u8 mFieldA0{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolfBallRoot, mIntSmashJudgeFrame_s, 0x20);
        BOTW_CHECK_OFFSET(GolfBallRoot, mIntSmashContinueFrame_s, 0x24);
        BOTW_CHECK_OFFSET(GolfBallRoot, mFloatJudgeSmash_s, 0x28);
        BOTW_CHECK_OFFSET(GolfBallRoot, mFloatJudgeStop_s, 0x2c);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField30, 0x30);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField34, 0x34);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField38, 0x38);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField3d, 0x3d);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField40, 0x40);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField44, 0x44);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField4c, 0x4c);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField50, 0x50);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField54, 0x54);
        BOTW_CHECK_OFFSET(GolfBallRoot, mField58, 0x58);
        BOTW_CHECK_OFFSET(GolfBallRoot, mFieldA0, 0xa0);
    }
};
BOTW_CHECK_SIZE(GolfBallRoot, 0xa4);

} // namespace uking::ai
