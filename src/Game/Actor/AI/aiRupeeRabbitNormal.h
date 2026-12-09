// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RupeeRabbitNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x240]{};
    gptr<const be<bool>> mDeleteEndNushiTime_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RupeeRabbitNormal, mDeleteEndNushiTime_m, 0x260);
    }
};
BOTW_CHECK_SIZE(RupeeRabbitNormal, 0x264);

} // namespace uking::ai
