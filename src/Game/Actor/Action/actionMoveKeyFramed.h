// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveKeyFramed : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mAxisY_d{};
    gptr<sead::Vector3f> mAxisZ_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveKeyFramed, mTargetPos_d, 0x10);
        BOTW_CHECK_OFFSET(MoveKeyFramed, mAxisY_d, 0x14);
        BOTW_CHECK_OFFSET(MoveKeyFramed, mAxisZ_d, 0x18);
    }
};
BOTW_CHECK_SIZE(MoveKeyFramed, 0x1c);

} // namespace uking::action
