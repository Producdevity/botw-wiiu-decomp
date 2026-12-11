// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IncreasePlayerMaxHeart : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValue_d{};
    gptr<be<bool>> mIsMoveCenter_d{};
    be<s32> mStep18{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IncreasePlayerMaxHeart, mValue_d, 0x10);
        BOTW_CHECK_OFFSET(IncreasePlayerMaxHeart, mIsMoveCenter_d, 0x14);
        BOTW_CHECK_OFFSET(IncreasePlayerMaxHeart, mStep18, 0x18);
    }
};
BOTW_CHECK_SIZE(IncreasePlayerMaxHeart, 0x1c);

} // namespace uking::action
