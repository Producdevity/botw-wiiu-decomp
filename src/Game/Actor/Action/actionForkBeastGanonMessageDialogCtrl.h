// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkBeastGanonMessageDialogCtrl : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<be<s32>> mGanonBeastVoiceSequenceCount_a{};
    gptr<be<bool>> mInBeastGanonVoiceSequence_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkBeastGanonMessageDialogCtrl, mGanonBeastVoiceSequenceCount_a, 0x18);
        BOTW_CHECK_OFFSET(ForkBeastGanonMessageDialogCtrl, mInBeastGanonVoiceSequence_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkBeastGanonMessageDialogCtrl, 0x20);

} // namespace uking::action
