// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSwordThrowElectricBall : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x58);
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const sead::Vector3f> mMoveOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mMoveSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(SiteBossSwordThrowElectricBall, mMoveOffset_s, 0x6c);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordThrowElectricBall, 0x70);

} // namespace uking::action
