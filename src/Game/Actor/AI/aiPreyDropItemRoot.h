// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyDropItemRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x12c]{};
    gptr<const be<s32>> mMaxDropCount_s{};
    gptr<const be<f32>> mForceDeleteInterval_s{};
    gptr<const sead::Vector3f> mInitialVelocity_s{};
    BOTW_PAD(0x158, 0xc);
    u8 mField164{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyDropItemRoot, mMaxDropCount_s, 0x14c);
        BOTW_CHECK_OFFSET(PreyDropItemRoot, mForceDeleteInterval_s, 0x150);
        BOTW_CHECK_OFFSET(PreyDropItemRoot, mInitialVelocity_s, 0x154);
        BOTW_CHECK_OFFSET(PreyDropItemRoot, mField164, 0x164);
    }
};
BOTW_CHECK_SIZE(PreyDropItemRoot, 0x168);

} // namespace uking::ai
