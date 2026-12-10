// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ThrowWeaponByBodyCenter : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x34);
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ThrowWeaponByBodyCenter, mASName_s, 0x44); }
};
BOTW_CHECK_SIZE(ThrowWeaponByBodyCenter, 0x4c);

} // namespace uking::action
