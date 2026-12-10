// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmChemicalDamaged : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xd4]{};
    gptr<const be<f32>> mResetChemicalTimer_s{};
    gptr<const be<bool>> mIsResetAllObject_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmChemicalDamaged, mResetChemicalTimer_s, 0xe4);
        BOTW_CHECK_OFFSET(SwarmChemicalDamaged, mIsResetAllObject_s, 0xe8);
    }
};
BOTW_CHECK_SIZE(SwarmChemicalDamaged, 0xec);

} // namespace uking::action
