// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelNavMeshMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u32> mNavHelper{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelNavMeshMove, mTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(LynelNavMeshMove, mNavHelper, 0x44);
    }
};
BOTW_CHECK_SIZE(LynelNavMeshMove, 0x48);

} // namespace uking::action
