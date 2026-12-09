// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MimicryResetCheck : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mResetRate_s{};
    gptr<be<s32>> mMimicryMaterial_a{};
    gptr<be<bool>> mIsStartResetMimicry_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MimicryResetCheck, mResetRate_s, 0x20);
        BOTW_CHECK_OFFSET(MimicryResetCheck, mMimicryMaterial_a, 0x24);
        BOTW_CHECK_OFFSET(MimicryResetCheck, mIsStartResetMimicry_a, 0x28);
    }
};
BOTW_CHECK_SIZE(MimicryResetCheck, 0x2c);

} // namespace uking::ai
