// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqTimeredTwoAction : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mFirstActionTime_s{};
    gptr<const be<s32>> mSecondActionTime_s{};
    gptr<const be<s32>> mAllActionTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqTimeredTwoAction, mFirstActionTime_s, 0x20);
        BOTW_CHECK_OFFSET(SeqTimeredTwoAction, mSecondActionTime_s, 0x24);
        BOTW_CHECK_OFFSET(SeqTimeredTwoAction, mAllActionTime_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SeqTimeredTwoAction, 0x2c);

} // namespace uking::ai
