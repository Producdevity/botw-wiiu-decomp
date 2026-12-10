// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BindActionForManyActor : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x7c);
    gptr<be<bool>> mIsKeepParentActor_d{};
    gptr<ksys::act::BaseProcLink> mParentActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BindActionForManyActor, mIsKeepParentActor_d, 0x8c);
        BOTW_CHECK_OFFSET(BindActionForManyActor, mParentActor_d, 0x90);
    }
};
BOTW_CHECK_SIZE(BindActionForManyActor, 0x94);

} // namespace uking::action
