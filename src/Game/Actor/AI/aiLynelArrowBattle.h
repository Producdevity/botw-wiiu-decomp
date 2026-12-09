// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelArrowBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mAttackCount_s{};
    sead::SafeString mFrontCheckBoneName_s{};
    gptr<const sead::Vector3f> mFrontDirFromBone_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelArrowBattle, mWeaponIdx_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelArrowBattle, mAttackCount_s, 0x50);
        BOTW_CHECK_OFFSET(LynelArrowBattle, mFrontCheckBoneName_s, 0x54);
        BOTW_CHECK_OFFSET(LynelArrowBattle, mFrontDirFromBone_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(LynelArrowBattle, 0x60);

} // namespace uking::ai
