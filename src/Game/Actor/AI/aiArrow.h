// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class Arrow : public ksys::act::ai::Ai {
  public:
    static Arrow* construct(Arrow* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x18);
    u8 mSub38[0x20]{};
    be<f32> mLifeTimer{};
    be<f32> mLifeTimerMax{};
    be<f32> mVal60{};
    be<f32> mVal64{};
    be<f32> mVal68{};
    be<f32> mVal6C{};
    be<f32> mVal70{};
    be<f32> mVal74{};
    be<f32> mVal78{};
    gptr<void> mVal7C{};
    BOTW_PAD(0x80, 0x8);
    gptr<const be<s32>> mLifeParam88{};
    u8 mPad8C{};
    u8 mFlag8D{};
    u8 mFlag8E{};
    u8 mPad8F[2]{};
    u8 mFlag91{};
    u8 mFlag92{};
    u8 mPad93[5]{};
    u8 mLink98[0xc]{};
    u8 mFlagA4{};
    BOTW_PAD(0xa5, 0x13);
    u8 mFlagB8{};
    BOTW_PAD(0xb9, 0x57);
    u8 mLink110[0xc]{};
    BOTW_PAD(0x11c, 0x20);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Arrow, mSub38, 0x38);
        BOTW_CHECK_OFFSET(Arrow, mLifeTimer, 0x58);
        BOTW_CHECK_OFFSET(Arrow, mVal64, 0x64);
        BOTW_CHECK_OFFSET(Arrow, mVal70, 0x70);
        BOTW_CHECK_OFFSET(Arrow, mVal7C, 0x7c);
        BOTW_CHECK_OFFSET(Arrow, mLifeParam88, 0x88);
        BOTW_CHECK_OFFSET(Arrow, mFlag8D, 0x8d);
        BOTW_CHECK_OFFSET(Arrow, mFlag8E, 0x8e);
        BOTW_CHECK_OFFSET(Arrow, mFlag91, 0x91);
        BOTW_CHECK_OFFSET(Arrow, mFlag92, 0x92);
        BOTW_CHECK_OFFSET(Arrow, mLink98, 0x98);
        BOTW_CHECK_OFFSET(Arrow, mFlagA4, 0xa4);
        BOTW_CHECK_OFFSET(Arrow, mFlagB8, 0xb8);
        BOTW_CHECK_OFFSET(Arrow, mLink110, 0x110);
    }
};
BOTW_CHECK_SIZE(Arrow, 0x13c);

} // namespace uking::ai
