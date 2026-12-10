// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyNoticeSound : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4);
    be<f32> mNoticeTimer{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyNoticeSound, mNoticeTimer, 0x24); }
};
BOTW_CHECK_SIZE(EnemyNoticeSound, 0x28);

} // namespace uking::ai
