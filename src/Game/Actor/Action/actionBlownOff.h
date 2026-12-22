// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BlownOff : public ksys::act::ai::Action {
  public:
    static void destroy(BlownOff* self, u32 flags);
    void leave_();
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x9c]{};
    gptr<const be<s32>> mAddTime_s{};
    gptr<const be<f32>> mLifeReflexRatio_s{};
    gptr<const be<f32>> mImpulseRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BlownOff, mAddTime_s, 0xac);
        BOTW_CHECK_OFFSET(BlownOff, mLifeReflexRatio_s, 0xb0);
        BOTW_CHECK_OFFSET(BlownOff, mImpulseRatio_s, 0xb4);
    }
};
BOTW_CHECK_SIZE(BlownOff, 0xb8);

} // namespace uking::action
