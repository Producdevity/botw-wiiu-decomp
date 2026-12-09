// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChmCheck : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mChmType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ChmCheck, mChmType_s, 0x20); }
};
BOTW_CHECK_SIZE(ChmCheck, 0x24);

} // namespace uking::ai
