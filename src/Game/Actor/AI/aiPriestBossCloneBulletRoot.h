// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossCloneBulletRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossCloneBulletRoot* construct(PriestBossCloneBulletRoot* self,
                                                const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x08);
    be<f32> mField28{};
    be<f32> mField2C{};
    be<f32> mField30{};
    BOTW_PAD(0x34, 0x0c);
    u8 mSubobject40[0x1c]{};
    be<u8> mFlag5C{};
    BOTW_PAD(0x5d, 0x03);
    gptr<const void> mSubobjectVtbl{};
    BOTW_PAD(0x64, 0x58);
    be<u8> mFlagBC{};
    BOTW_PAD(0xbd, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mField28, 0x28);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mField2C, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mField30, 0x30);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mSubobject40, 0x40);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mFlag5C, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mSubobjectVtbl, 0x60);
        BOTW_CHECK_OFFSET(PriestBossCloneBulletRoot, mFlagBC, 0xbc);
    }
};
BOTW_CHECK_SIZE(PriestBossCloneBulletRoot, 0xc0);

} // namespace uking::ai
