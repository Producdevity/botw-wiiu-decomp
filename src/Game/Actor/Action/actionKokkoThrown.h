// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KokkoThrown : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<f32>> mGravityScale_s{};
    gptr<be<bool>> mIsChangeableStateFreeFall_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KokkoThrown, mGravityScale_s, 0x60);
        BOTW_CHECK_OFFSET(KokkoThrown, mIsChangeableStateFreeFall_a, 0x64);
    }
};
BOTW_CHECK_SIZE(KokkoThrown, 0x68);

} // namespace uking::action
