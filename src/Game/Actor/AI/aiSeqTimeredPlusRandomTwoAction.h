// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqTimeredPlusRandomTwoAction : public ksys::act::ai::Action {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<s32>> mFirstActionRandMax_s{};
    gptr<const be<s32>> mSecondActionRandMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqTimeredPlusRandomTwoAction, mFirstActionRandMax_s, 0x48);
        BOTW_CHECK_OFFSET(SeqTimeredPlusRandomTwoAction, mSecondActionRandMax_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(SeqTimeredPlusRandomTwoAction, 0x50);

} // namespace uking::ai
