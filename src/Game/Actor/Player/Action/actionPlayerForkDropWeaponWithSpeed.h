// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Action/actionForkDropWeaponWithSpeed.h"
#include "prim/seadSafeString.h"

namespace uking::action {

class PlayerForkDropWeaponWithSpeed : public ForkDropWeaponWithSpeed {
  public:
    static PlayerForkDropWeaponWithSpeed* construct(PlayerForkDropWeaponWithSpeed* self,
                                                    const ksys::act::ai::ActionBase::InitArg& arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mDropActive{};
    BOTW_PAD(0x25, 0x03);
    sead::FixedSafeString<0x40> mWeaponName{sead::SafeString::NoInitTag{}};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerForkDropWeaponWithSpeed, mDropActive, 0x24);
        BOTW_CHECK_OFFSET(PlayerForkDropWeaponWithSpeed, mWeaponName, 0x28);
    }
};
BOTW_CHECK_SIZE(PlayerForkDropWeaponWithSpeed, 0x74);

} // namespace uking::action
