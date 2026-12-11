// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RandomSelectThreeActionBase : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mCorrectRatioA_s{};
    gptr<const be<f32>> mCorrectRatioB_s{};
    gptr<const be<f32>> mCorrectRatioC_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomSelectThreeActionBase, mCorrectRatioA_s, 0x20);
        BOTW_CHECK_OFFSET(RandomSelectThreeActionBase, mCorrectRatioB_s, 0x24);
        BOTW_CHECK_OFFSET(RandomSelectThreeActionBase, mCorrectRatioC_s, 0x28);
    }
};
BOTW_CHECK_SIZE(RandomSelectThreeActionBase, 0x2c);

} // namespace uking::ai
