// Dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "Game/Actor/AI/aiSkeleton.h"
#include "math/seadVector.h"

namespace uking::ai {

class ChmVolRateCheckBlankOk : public ksys::act::ai::Ai {
  public:
    struct Box3f {
        sead::Vector3f min{};
        sead::Vector3f max{};
    };
    BOTW_CHECK_SIZE(Box3f, 0x18);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mVolTh_s{};
    gptr<const be<f32>> mDebugScale_s{};
    gptr<const be<bool>> mDebugDraw_s{};
    gptr<const be<bool>> mIsInvalidBreakJudge_s{};
    gptr<const be<s32>> mFreezeTarget_m{};
    gptr<const be<f32>> mIceBreakScale_m{};
    Box3f mBox38{};
    be<u32> mField50{};
    std::array<sead::Vector3f, 8> mVertices{};
    Box3f mBoxB4{};
    be<f32> mVolCC{};
    be<f32> mVolD0{};
    u8 mEnabledD4{};
    u8 mPadD5[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mVolTh_s, 0x20);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mDebugScale_s, 0x24);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mDebugDraw_s, 0x28);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mIsInvalidBreakJudge_s, 0x2c);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mFreezeTarget_m, 0x30);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mIceBreakScale_m, 0x34);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mBox38, 0x38);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mField50, 0x50);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mVertices, 0x54);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mBoxB4, 0xb4);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mVolCC, 0xcc);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mVolD0, 0xd0);
        BOTW_CHECK_OFFSET(ChmVolRateCheckBlankOk, mEnabledD4, 0xd4);
    }
};
BOTW_CHECK_SIZE(ChmVolRateCheckBlankOk, 0xd8);

} // namespace uking::ai
