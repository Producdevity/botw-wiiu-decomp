// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ASWeaponRoot : public ksys::act::ai::Ai {
  public:
    static ASWeaponRoot* construct(ASWeaponRoot* self, const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x88]{};
    sead::SafeString mEquiped_s{};
    sead::SafeString mUnEquiped_s{};
    sead::SafeString mThrown_s{};
    sead::SafeString mStick_s{};
    sead::SafeString mCancelStick_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ASWeaponRoot, mEquiped_s, 0xa8);
        BOTW_CHECK_OFFSET(ASWeaponRoot, mUnEquiped_s, 0xb0);
        BOTW_CHECK_OFFSET(ASWeaponRoot, mThrown_s, 0xb8);
        BOTW_CHECK_OFFSET(ASWeaponRoot, mStick_s, 0xc0);
        BOTW_CHECK_OFFSET(ASWeaponRoot, mCancelStick_s, 0xc8);
    }
};
BOTW_CHECK_SIZE(ASWeaponRoot, 0xd0);

} // namespace uking::ai
