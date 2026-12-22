// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeltConveyor : public ksys::act::ai::Action {
  public:
    static BeltConveyor* construct(BeltConveyor* self, const InitArg* arg);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<f32>> mASRate_s{};
    gptr<const be<bool>> mIsReverse_s{};
    sead::SafeString mASName_s{};
    gptr<const be<f32>> mRotateSpeed_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeltConveyor, mASRate_s, 0x38);
        BOTW_CHECK_OFFSET(BeltConveyor, mIsReverse_s, 0x3c);
        BOTW_CHECK_OFFSET(BeltConveyor, mASName_s, 0x40);
        BOTW_CHECK_OFFSET(BeltConveyor, mRotateSpeed_m, 0x48);
    }
};
BOTW_CHECK_SIZE(BeltConveyor, 0x4c);

} // namespace uking::action
