// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InWaterSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mOutWaterDepth_s{};
    gptr<const be<bool>> mIsCheckEveryFrame_s{};
    gptr<const be<bool>> mIsForceChange_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InWaterSelect, mInWaterDepth_s, 0x20);
        BOTW_CHECK_OFFSET(InWaterSelect, mOutWaterDepth_s, 0x24);
        BOTW_CHECK_OFFSET(InWaterSelect, mIsCheckEveryFrame_s, 0x28);
        BOTW_CHECK_OFFSET(InWaterSelect, mIsForceChange_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(InWaterSelect, 0x30);

} // namespace uking::ai
