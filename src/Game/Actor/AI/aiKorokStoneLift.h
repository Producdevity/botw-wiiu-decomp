// Dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class KorokStoneLift : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x60);
    sead::Vector3f mOffsetPos{};
    std::array<sead::Vector3f, 3> mAxes{};
    std::array<sead::Vector3f, 4> mSavedVecs{};
    be<u32> mPrimaryAxisIdx{};
    be<f32> mRotAngle{};
    be<f32> mRotSpeed{};
    be<f32> mFieldEc{};
    u8 mFieldF0{};
    BOTW_PAD(0xf1, 0x03);
    be<f32> mFieldF4{};
    u8 mFieldF8{};
    u8 mFieldF9{};
    u8 mFieldFa{};
    u8 mPadFb{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokStoneLift, mOffsetPos, 0x80);
        BOTW_CHECK_OFFSET(KorokStoneLift, mAxes, 0x8c);
        BOTW_CHECK_OFFSET(KorokStoneLift, mSavedVecs, 0xb0);
        BOTW_CHECK_OFFSET(KorokStoneLift, mPrimaryAxisIdx, 0xe0);
        BOTW_CHECK_OFFSET(KorokStoneLift, mRotAngle, 0xe4);
        BOTW_CHECK_OFFSET(KorokStoneLift, mRotSpeed, 0xe8);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldEc, 0xec);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldF0, 0xf0);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldF4, 0xf4);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldF8, 0xf8);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldF9, 0xf9);
        BOTW_CHECK_OFFSET(KorokStoneLift, mFieldFa, 0xfa);
    }
};
BOTW_CHECK_SIZE(KorokStoneLift, 0xfc);

} // namespace uking::ai
