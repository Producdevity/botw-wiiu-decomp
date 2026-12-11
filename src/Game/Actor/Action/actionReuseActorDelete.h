// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ReuseActorDelete : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsCheckCreateParent_s{};
    gptr<const be<bool>> mIsCheckBulletAttacker_s{};
    gptr<const be<bool>> mIsCheckBulletHolder_s{};
    gptr<const be<bool>> mIsReuseActor_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReuseActorDelete, mIsCheckCreateParent_s, 0x10);
        BOTW_CHECK_OFFSET(ReuseActorDelete, mIsCheckBulletAttacker_s, 0x14);
        BOTW_CHECK_OFFSET(ReuseActorDelete, mIsCheckBulletHolder_s, 0x18);
        BOTW_CHECK_OFFSET(ReuseActorDelete, mIsReuseActor_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(ReuseActorDelete, 0x20);

} // namespace uking::action
