// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MarkPosition : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mPositionX_d{};
    gptr<be<f32>> mPositionY_d{};
    gptr<be<f32>> mPositionZ_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MarkPosition, mPositionX_d, 0x10);
        BOTW_CHECK_OFFSET(MarkPosition, mPositionY_d, 0x14);
        BOTW_CHECK_OFFSET(MarkPosition, mPositionZ_d, 0x18);
    }
};
BOTW_CHECK_SIZE(MarkPosition, 0x1c);

} // namespace uking::action
