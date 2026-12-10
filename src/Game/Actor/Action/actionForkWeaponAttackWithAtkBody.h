// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWeaponAttackWithAtkBody : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x2c);
    sead::SafeString mAtkBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWeaponAttackWithAtkBody, mAtkBodyName_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(ForkWeaponAttackWithAtkBody, 0x44);

} // namespace uking::action
