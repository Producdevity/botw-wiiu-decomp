// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ViewfrustumCheckTagRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAllwaysOnDisFromPlayer_m{};
    gptr<const be<f32>> mAllwaysOnCamDir_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ViewfrustumCheckTagRoot, mAllwaysOnDisFromPlayer_m, 0x20);
        BOTW_CHECK_OFFSET(ViewfrustumCheckTagRoot, mAllwaysOnCamDir_m, 0x24);
    }
};
BOTW_CHECK_SIZE(ViewfrustumCheckTagRoot, 0x28);

} // namespace uking::ai
