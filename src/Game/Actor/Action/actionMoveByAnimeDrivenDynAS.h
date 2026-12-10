// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveByAnimeDrivenDynAS : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    sead::SafeString mDynASKeyName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveByAnimeDrivenDynAS, mDynASKeyName_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(MoveByAnimeDrivenDynAS, 0x34);

} // namespace uking::action
