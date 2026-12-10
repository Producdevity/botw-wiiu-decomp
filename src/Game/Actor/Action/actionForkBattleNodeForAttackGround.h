// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkBattleNodeForAttackGround : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsOffsetFromBaseBone_s{};
    gptr<const sead::Vector3f> mAttackPosOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkBattleNodeForAttackGround, mIsOffsetFromBaseBone_s, 0x10);
        BOTW_CHECK_OFFSET(ForkBattleNodeForAttackGround, mAttackPosOffset_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkBattleNodeForAttackGround, 0x18);

} // namespace uking::action
