// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadSafeString.h"

namespace uking::ai {

class SeqIfElseAction : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool isFinished() const;

  protected:
    gptr<const be<s32>> mFailType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SeqIfElseAction, mFailType_s, 0x20); }
};
BOTW_CHECK_SIZE(SeqIfElseAction, 0x24);

} // namespace uking::ai
