// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpToAnchor : public ksys::act::ai::Action {
  public:
    static WarpToAnchor* construct(WarpToAnchor* self, const InitArg* arg);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mDirectionY_d{};
    gptr<be<f32>> mDestinationY_d{};
    gptr<be<f32>> mDestinationZ_d{};
    gptr<be<f32>> mDestinationX_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpToAnchor, mDirectionY_d, 0x10);
        BOTW_CHECK_OFFSET(WarpToAnchor, mDestinationY_d, 0x14);
        BOTW_CHECK_OFFSET(WarpToAnchor, mDestinationZ_d, 0x18);
        BOTW_CHECK_OFFSET(WarpToAnchor, mDestinationX_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(WarpToAnchor, 0x20);

} // namespace uking::action
