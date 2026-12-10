// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InWaterKeepSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    BOTW_PAD(0x20, 0x4);
    gptr<const be<f32>> mDepth_s{};
    BOTW_PAD(0x28, 0x8);
    gptr<u8> mIsKeepInWater_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InWaterKeepSelect, mDepth_s, 0x24);
        BOTW_CHECK_OFFSET(InWaterKeepSelect, mIsKeepInWater_a, 0x30);
    }
};
BOTW_CHECK_SIZE(InWaterKeepSelect, 0x34);

} // namespace uking::ai
