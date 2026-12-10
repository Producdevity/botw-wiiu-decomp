// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TerrainCalcCenter : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mlevel_d{};
    gptr<be<s32>> mtype_d{};
    gptr<be<s32>> mmeshReso_d{};
    gptr<sead::Vector3f> mpos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TerrainCalcCenter, mlevel_d, 0x10);
        BOTW_CHECK_OFFSET(TerrainCalcCenter, mtype_d, 0x14);
        BOTW_CHECK_OFFSET(TerrainCalcCenter, mmeshReso_d, 0x18);
        BOTW_CHECK_OFFSET(TerrainCalcCenter, mpos_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(TerrainCalcCenter, 0x20);

} // namespace uking::action
