// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnCliffWait : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mAngReduceRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnCliffWait, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(OnCliffWait, mAngReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(OnCliffWait, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(OnCliffWait, 0x20);

} // namespace uking::action
