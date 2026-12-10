// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalMove : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x28);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mFinRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalMove, mWeaponIdx_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalMove, mFinRadius_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(AnimalMove, 0x40);

} // namespace uking::action
