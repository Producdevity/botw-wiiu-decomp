// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RestLifeSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mLifeRatio_s{};
    gptr<const be<bool>> mIsTrgOnly_s{};
    gptr<const be<bool>> mIsEnter_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RestLifeSelect, mLifeRatio_s, 0x20);
        BOTW_CHECK_OFFSET(RestLifeSelect, mIsTrgOnly_s, 0x24);
        BOTW_CHECK_OFFSET(RestLifeSelect, mIsEnter_s, 0x28);
    }
};
BOTW_CHECK_SIZE(RestLifeSelect, 0x2c);

} // namespace uking::ai
