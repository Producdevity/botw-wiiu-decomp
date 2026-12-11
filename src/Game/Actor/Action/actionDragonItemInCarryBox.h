// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonItemInCarryBox : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<be<bool>> mIsInsideObserverArea_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonItemInCarryBox, mIsInsideObserverArea_a, 0x18);
    }
};
BOTW_CHECK_SIZE(DragonItemInCarryBox, 0x1c);

} // namespace uking::action
