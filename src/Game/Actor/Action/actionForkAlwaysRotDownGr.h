// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysRotDownGr : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mGroundRotAngle_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkAlwaysRotDownGr, mGroundRotAngle_s, 0x10); }
};
BOTW_CHECK_SIZE(ForkAlwaysRotDownGr, 0x14);

} // namespace uking::action
