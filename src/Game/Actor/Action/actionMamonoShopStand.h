// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MamonoShopStand : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::Vector3f mField10{};
    be<f32> mFloat1C{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MamonoShopStand, mField10, 0x10);
        BOTW_CHECK_OFFSET(MamonoShopStand, mFloat1C, 0x1c);
    }
};
BOTW_CHECK_SIZE(MamonoShopStand, 0x20);

} // namespace uking::action
