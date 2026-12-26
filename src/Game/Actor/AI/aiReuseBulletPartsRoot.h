// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

class ReuseBulletPartsRoot : public ksys::act::ai::Ai {
  public:
    static ReuseBulletPartsRoot* construct(ReuseBulletPartsRoot* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x34]{};
    u8 mIsFinished{};
    u8 mPad55[0x3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ReuseBulletPartsRoot, mIsFinished, 0x54); }
};
BOTW_CHECK_SIZE(ReuseBulletPartsRoot, 0x58);

} // namespace uking::ai
