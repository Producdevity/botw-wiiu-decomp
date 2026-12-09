// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RailMoveRandomIgnoreStop : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x58]{};
    gptr<const be<s32>> mStopRate_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RailMoveRandomIgnoreStop, mStopRate_s, 0x78); }
};
BOTW_CHECK_SIZE(RailMoveRandomIgnoreStop, 0x7c);

} // namespace uking::ai
