// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyNoticeLimit : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mOverNum_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyNoticeLimit, mOverNum_s, 0x20); }
};
BOTW_CHECK_SIZE(EnemyNoticeLimit, 0x24);

} // namespace uking::ai
