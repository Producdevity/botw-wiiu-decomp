// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChemicalAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<bool>> mIsUseMyRange_s{};
    gptr<const be<s32>> mAttackType_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalAttack, mIsUseMyRange_s, 0x50);
        BOTW_CHECK_OFFSET(ChemicalAttack, mAttackType_s, 0x54);
    }
};
BOTW_CHECK_SIZE(ChemicalAttack, 0x58);

} // namespace uking::action
