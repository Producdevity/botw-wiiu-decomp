// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GolemWeakPointRoot : public ksys::act::ai::Ai {
  public:
    static GolemWeakPointRoot* construct(GolemWeakPointRoot* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x14);
    u8 mParentLink[0x100]{};
    be<f32> mStartPosX{};
    be<f32> mStartPosY{};
    be<f32> mStartPosZ{};
    BOTW_PAD(0x140, 0x4);
    u8 mField144[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mParentLink, 0x34);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosX, 0x134);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosY, 0x138);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mStartPosZ, 0x13c);
        BOTW_CHECK_OFFSET(GolemWeakPointRoot, mField144, 0x144);
    }
};

} // namespace uking::ai
