// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAnimalASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAllowChangeableFrame_s{};
    gptr<const be<s32>> mSelectNextGearType_s{};
    gptr<const be<s32>> mSelectNextGear_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAnimalASPlay, mAllowChangeableFrame_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAnimalASPlay, mSelectNextGearType_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAnimalASPlay, mSelectNextGear_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAnimalASPlay, mIsIgnoreSameAS_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAnimalASPlay, mASKeyName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkAnimalASPlay, 0x28);

} // namespace uking::action
