// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SystemHideChase : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SystemHideChase, mTargetPos_d, 0x24); }
};
BOTW_CHECK_SIZE(SystemHideChase, 0x28);

} // namespace uking::action
