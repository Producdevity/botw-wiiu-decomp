// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ItemConductorDemoBind : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mRotOffsetX_d{};
    gptr<be<f32>> mRotOffsetY_d{};
    gptr<be<f32>> mRotOffsetZ_d{};
    gptr<be<f32>> mTransOffsetX_d{};
    gptr<be<f32>> mTransOffsetY_d{};
    gptr<be<f32>> mTransOffsetZ_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};
    sead::SafeString mNodeName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mRotOffsetX_d, 0x10);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mRotOffsetY_d, 0x14);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mRotOffsetZ_d, 0x18);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mTransOffsetX_d, 0x1c);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mTransOffsetY_d, 0x20);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mTransOffsetZ_d, 0x24);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mActorName_d, 0x28);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mUniqueName_d, 0x30);
        BOTW_CHECK_OFFSET(ItemConductorDemoBind, mNodeName_d, 0x38);
    }
};
BOTW_CHECK_SIZE(ItemConductorDemoBind, 0x40);

} // namespace uking::action
