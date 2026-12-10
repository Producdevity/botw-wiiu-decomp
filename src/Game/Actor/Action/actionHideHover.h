// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HideHover : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mTimer_s{};
    gptr<const be<bool>> mIsKeepLifeGage_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    sead::SafeString mEffectName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HideHover, mTimer_s, 0x10);
        BOTW_CHECK_OFFSET(HideHover, mIsKeepLifeGage_s, 0x14);
        BOTW_CHECK_OFFSET(HideHover, mIsChangeable_s, 0x18);
        BOTW_CHECK_OFFSET(HideHover, mEffectName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(HideHover, 0x24);

} // namespace uking::action
