// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/actorHelpers.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemySearchShieldItemFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();

  protected:
    u8 mStatePad[0xfc]{};
    gptr<const be<s32>> mShieldIdx_s{};
    gptr<const be<f32>> mSearchShieldDist_s{};
    gptr<const be<f32>> mNoShieldSearchDist_s{};
    gptr<const be<f32>> mSearchObjectDist_s{};
    gptr<const be<f32>> mItemChaseableSpd_s{};
    gptr<const be<f32>> mItemChasealeRot_s{};
    gptr<const be<bool>> mCanGrabHeavy_s{};
    uking::actor::ProcLink mLink138{};
    uking::actor::ProcLink mLink144{};
    u8 mFlag150{};
    u8 mPad151[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mShieldIdx_s, 0x11c);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mSearchShieldDist_s, 0x120);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mNoShieldSearchDist_s, 0x124);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mSearchObjectDist_s, 0x128);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mItemChaseableSpd_s, 0x12c);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mItemChasealeRot_s, 0x130);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mCanGrabHeavy_s, 0x134);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mLink138, 0x138);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mLink144, 0x144);
        BOTW_CHECK_OFFSET(EnemySearchShieldItemFindPlayer, mFlag150, 0x150);
    }
};
BOTW_CHECK_SIZE(EnemySearchShieldItemFindPlayer, 0x154);

} // namespace uking::ai
