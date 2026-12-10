// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EquipedAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mNodeName_d{};
    gptr<sead::Vector3f> mRotOffset_d{};
    gptr<sead::Vector3f> mTransOffset_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EquipedAction, mNodeName_d, 0x10);
        BOTW_CHECK_OFFSET(EquipedAction, mRotOffset_d, 0x18);
        BOTW_CHECK_OFFSET(EquipedAction, mTransOffset_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EquipedAction, 0x20);

} // namespace uking::action
