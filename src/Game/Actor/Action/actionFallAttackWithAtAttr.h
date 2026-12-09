// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FallAttackWithAtAttr : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<s32>> mAtAttrNoWeapon_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FallAttackWithAtAttr, mAtAttr_s, 0x48);
        BOTW_CHECK_OFFSET(FallAttackWithAtAttr, mAtAttrNoWeapon_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(FallAttackWithAtAttr, 0x50);

} // namespace uking::action
