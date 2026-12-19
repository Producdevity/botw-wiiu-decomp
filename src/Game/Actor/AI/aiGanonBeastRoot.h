// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBeastRoot : public ksys::act::ai::Ai {
  public:
    static GanonBeastRoot* construct(GanonBeastRoot* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<u8> mFlagPtr20{};
    BOTW_PAD(0x24, 0x08);
    u8 mSub2C[0x24]{};
    be<f32> mFloat50{};
    be<f32> mFloat54{};
    be<f32> mFloat58{};
    be<f32> mFloat5C{};
    BOTW_PAD(0x60, 0x1c);
    u8 mFlag7C{};
    u8 mFlag7D{};
    BOTW_PAD(0x7e, 0x16);
    gptr<const be<f32>> mFloatPtr94{};
    BOTW_PAD(0x98, 0x10);
    gptr<void> mLinkMgrA8{};
    be<s32> mLinkIdxAC{};
    u8 mLinkFlagB0{};
    BOTW_PAD(0xb1, 0x0b);
    u8 mFlagBC{};
    BOTW_PAD(0xbd, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFlagPtr20, 0x20);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mSub2C, 0x2c);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFloat50, 0x50);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFloat5C, 0x5c);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFlag7C, 0x7c);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFloatPtr94, 0x94);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mLinkMgrA8, 0xa8);
        BOTW_CHECK_OFFSET(GanonBeastRoot, mFlagBC, 0xbc);
    }
};
BOTW_CHECK_SIZE(GanonBeastRoot, 0xc0);

} // namespace uking::ai
