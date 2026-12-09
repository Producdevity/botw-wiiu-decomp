// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwitchDistance : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mOnDis_s{};
    gptr<const be<f32>> mOffsetDis_s{};
    gptr<const be<bool>> mChangeSeq_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchDistance, mOnDis_s, 0x20);
        BOTW_CHECK_OFFSET(SwitchDistance, mOffsetDis_s, 0x24);
        BOTW_CHECK_OFFSET(SwitchDistance, mChangeSeq_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SwitchDistance, 0x2c);

} // namespace uking::ai
