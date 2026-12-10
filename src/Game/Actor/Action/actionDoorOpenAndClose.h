// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DoorOpenAndClose : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mDynASKey_d{};
    gptr<ksys::act::BaseProcLink> mDynOwner_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DoorOpenAndClose, mDynASKey_d, 0x10);
        BOTW_CHECK_OFFSET(DoorOpenAndClose, mDynOwner_d, 0x18);
    }
};
BOTW_CHECK_SIZE(DoorOpenAndClose, 0x1c);

} // namespace uking::action
