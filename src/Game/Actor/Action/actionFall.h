// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Fall : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Fall, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(Fall, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(Fall, 0x1c);

} // namespace uking::action
