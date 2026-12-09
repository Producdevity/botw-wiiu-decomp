// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainElectricCannonRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<f32>> mSearchMaxDistLoiter_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainElectricCannonRoot, mSearchMaxDistLoiter_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(RemainElectricCannonRoot, 0x40);

} // namespace uking::ai
