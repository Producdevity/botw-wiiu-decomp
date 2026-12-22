// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GiantSleepNormal : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<f32>> mForceAwakeDist_s{};
    sead::SafeString mAwakeRbName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantSleepNormal, mForceAwakeDist_s, 0x3c);
        BOTW_CHECK_OFFSET(GiantSleepNormal, mAwakeRbName_s, 0x40);
    }
};
BOTW_CHECK_SIZE(GiantSleepNormal, 0x48);

} // namespace uking::ai
