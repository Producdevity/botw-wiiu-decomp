// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemySearch : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ListNode {
        gptr<ListNode> mPrev{};
        gptr<ListNode> mNext{};
    };
    BOTW_CHECK_SIZE(ListNode, 0x8);

    struct NodePool {
        ListNode mHead{};
        be<s32> mCount{};
        gptr<void> mFreeHead{};
    };
    BOTW_CHECK_SIZE(NodePool, 0x10);

    BOTW_PAD(0x20, 0x28);
    NodePool mPool48{};
    BOTW_PAD(0x58, 0x554);
    gptr<const be<s32>> mEquipItemSearchIdx_s{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mSearchDist_s{};
    gptr<const be<f32>> mSearchAng_s{};
    gptr<const be<bool>> mIsUseSight_s{};
    gptr<const be<f32>> mLineReachableWeaponDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemySearch, mPool48, 0x48);
        BOTW_CHECK_OFFSET(EnemySearch, mEquipItemSearchIdx_s, 0x5ac);
        BOTW_CHECK_OFFSET(EnemySearch, mRepathTime_s, 0x5b0);
        BOTW_CHECK_OFFSET(EnemySearch, mSearchDist_s, 0x5b4);
        BOTW_CHECK_OFFSET(EnemySearch, mSearchAng_s, 0x5b8);
        BOTW_CHECK_OFFSET(EnemySearch, mIsUseSight_s, 0x5bc);
        BOTW_CHECK_OFFSET(EnemySearch, mLineReachableWeaponDist_s, 0x5c0);
    }
};
BOTW_CHECK_SIZE(EnemySearch, 0x5c4);

} // namespace uking::ai
