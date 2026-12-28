// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnIgnite : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<const be<f32>> mRotSpd_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x48, 0x3c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnIgnite, mRotSpd_s, 0x40);
        BOTW_CHECK_OFFSET(TurnIgnite, mTargetPos_d, 0x44);
    }
};
BOTW_CHECK_SIZE(TurnIgnite, 0x84);

} // namespace uking::action
