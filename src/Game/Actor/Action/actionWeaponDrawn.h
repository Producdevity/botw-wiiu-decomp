// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WeaponDrawn : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<s32>> mWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WeaponDrawn, mWeaponIdx_s, 0x24); }
};
BOTW_CHECK_SIZE(WeaponDrawn, 0x28);

} // namespace uking::action
