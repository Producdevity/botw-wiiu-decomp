// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DgnObjDlcGondolaCreateTag : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_s{};
    gptr<const be<f32>> mIntervalTime_m{};
    gptr<const be<f32>> mRailMoveSpeed_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mActorName_s, 0x10);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mIntervalTime_m, 0x18);
        BOTW_CHECK_OFFSET(DgnObjDlcGondolaCreateTag, mRailMoveSpeed_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(DgnObjDlcGondolaCreateTag, 0x20);

} // namespace uking::action
