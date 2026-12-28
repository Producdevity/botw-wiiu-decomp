// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRiddenByNPC : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mNavMeshCharacterScaleAtPrecise_s{};
    sead::Vector3f mVec2C{};
    be<f32> mVal38{};
    be<f32> mVal3C{};
    be<f32> mVal40{};
    be<f32> mVal44{};
    gptr<void> mTarget48{};
    u8 mFlag4C{};
    u8 mPad4D[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mNavMeshCharacterScaleAtPrecise_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mVec2C, 0x2c);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mVal38, 0x38);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mVal3C, 0x3c);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mVal40, 0x40);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mVal44, 0x44);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mTarget48, 0x48);
        BOTW_CHECK_OFFSET(HorseRiddenByNPC, mFlag4C, 0x4c);
    }
};
BOTW_CHECK_SIZE(HorseRiddenByNPC, 0x50);

} // namespace uking::ai
