// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkBoneControlFrontGround : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const sead::Vector3f> mTargetOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkBoneControlFrontGround, mTargetOffset_s, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkBoneControlFrontGround, 0x14);

} // namespace uking::action
