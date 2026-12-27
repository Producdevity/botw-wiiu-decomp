// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BowShoot : public ksys::act::ai::Ai {
  public:
    static BowShoot* construct(BowShoot* self, const InitArg* arg);
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mFlag20{};
    u8 mPad21[0xdb]{};
    be<u8> mFlagFc{};
    be<u8> mFlagFd{};
    be<s8> mFlagFe{};
    u8 mPadFf{};
    sead::SafeString mArrowName{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowShoot, mFlag20, 0x20);
        BOTW_CHECK_OFFSET(BowShoot, mFlagFc, 0xfc);
        BOTW_CHECK_OFFSET(BowShoot, mFlagFd, 0xfd);
        BOTW_CHECK_OFFSET(BowShoot, mFlagFe, 0xfe);
        BOTW_CHECK_OFFSET(BowShoot, mArrowName, 0x100);
    }
};
BOTW_CHECK_SIZE(BowShoot, 0x108);

} // namespace uking::ai
