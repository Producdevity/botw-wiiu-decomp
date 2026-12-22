// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BattleHover : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x34);
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    u8 mTurnCtrl[0x24]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BattleHover, mRotSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(BattleHover, mTargetPos_d, 0x48);
        BOTW_CHECK_OFFSET(BattleHover, mTurnCtrl, 0x4c);
    }
};
BOTW_CHECK_SIZE(BattleHover, 0x70);

} // namespace uking::action
