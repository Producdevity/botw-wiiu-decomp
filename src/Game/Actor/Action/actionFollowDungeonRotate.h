// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FollowDungeonRotate : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsChangeableOnEnter_s{};
    gptr<const be<bool>> mIsSetNoHit_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FollowDungeonRotate, mIsChangeableOnEnter_s, 0x10);
        BOTW_CHECK_OFFSET(FollowDungeonRotate, mIsSetNoHit_s, 0x14);
    }
};
BOTW_CHECK_SIZE(FollowDungeonRotate, 0x18);

} // namespace uking::action
