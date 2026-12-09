// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InsectRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x80]{};
    gptr<const be<bool>> mIsEscapeInWater_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(InsectRoot, mIsEscapeInWater_s, 0xa0); }
};
BOTW_CHECK_SIZE(InsectRoot, 0xa4);

} // namespace uking::ai
