// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSandwormAtkCol : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mMinDamage_s{};
    gptr<const be<bool>> mIsUseTossAt_s{};
    gptr<const be<bool>> mIsColNoHitPlayer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSandwormAtkCol, mMinDamage_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSandwormAtkCol, mIsUseTossAt_s, 0x14);
        BOTW_CHECK_OFFSET(ForkSandwormAtkCol, mIsColNoHitPlayer_s, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkSandwormAtkCol, 0x1c);

} // namespace uking::action
