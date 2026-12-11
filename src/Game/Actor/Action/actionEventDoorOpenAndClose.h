// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventDoorOpenAndClose : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    gptr<be<bool>> mDynIsOpenToInside_d{};
    gptr<be<bool>> mDynIsOpen_d{};
    gptr<be<bool>> mIsOpenDoor_a{};
    gptr<be<bool>> mIsOpenToInside_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventDoorOpenAndClose, mDynIsOpenToInside_d, 0x1c);
        BOTW_CHECK_OFFSET(EventDoorOpenAndClose, mDynIsOpen_d, 0x20);
        BOTW_CHECK_OFFSET(EventDoorOpenAndClose, mIsOpenDoor_a, 0x24);
        BOTW_CHECK_OFFSET(EventDoorOpenAndClose, mIsOpenToInside_a, 0x28);
    }
};
BOTW_CHECK_SIZE(EventDoorOpenAndClose, 0x2c);

} // namespace uking::action
