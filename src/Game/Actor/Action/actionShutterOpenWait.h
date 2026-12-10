// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ShutterOpenWait : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mASName_s{};
    gptr<const be<s32>> mMoveAxis_m{};
    gptr<const be<f32>> mMoveDis_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShutterOpenWait, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(ShutterOpenWait, mMoveAxis_m, 0x18);
        BOTW_CHECK_OFFSET(ShutterOpenWait, mMoveDis_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(ShutterOpenWait, 0x20);

} // namespace uking::action
