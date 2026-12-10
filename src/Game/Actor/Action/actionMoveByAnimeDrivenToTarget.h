// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveByAnimeDrivenToTarget : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<f32>> mAnimRotateMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveByAnimeDrivenToTarget, mAnimRotateMax_s, 0x2c);
        BOTW_CHECK_OFFSET(MoveByAnimeDrivenToTarget, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(MoveByAnimeDrivenToTarget, 0x34);

} // namespace uking::action
