// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadSafeString.h"

namespace uking::action {

class ForkChemicalChuchuAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<s32>> mLandAtkTime_s{};
    gptr<const be<f32>> mLandAtkRadius_s{};
    gptr<void> mAttackObj{};
    BOTW_PAD(0x6c, 0x04);
    be<f32> mOrigRadius{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mLandAtkTime_s, 0x60);
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mLandAtkRadius_s, 0x64);
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mAttackObj, 0x68);
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mOrigRadius, 0x70);
    }
};
BOTW_CHECK_SIZE(ForkChemicalChuchuAttack, 0x74);

} // namespace uking::action
