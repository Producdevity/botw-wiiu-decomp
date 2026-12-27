// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseDie : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<s32>> mDyingFrames_s{};
    gptr<const be<bool>> mCheckIfStable_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseDie, mDyingFrames_s, 0x10);
        BOTW_CHECK_OFFSET(HorseDie, mCheckIfStable_s, 0x14);
        BOTW_CHECK_OFFSET(HorseDie, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(HorseDie, 0x20);

} // namespace uking::action
