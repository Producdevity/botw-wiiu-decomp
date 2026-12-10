// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossSideMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x80);
    gptr<const be<s32>> mRotDir_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossSideMove, mRotDir_s, 0x90);
        BOTW_CHECK_OFFSET(PriestBossSideMove, mIsIgnoreSame_s, 0x94);
        BOTW_CHECK_OFFSET(PriestBossSideMove, mASName_s, 0x98);
    }
};
BOTW_CHECK_SIZE(PriestBossSideMove, 0xa0);

} // namespace uking::action
