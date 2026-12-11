// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WolfLinkAmiiboRegister : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mSpawnFlags_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkAmiiboRegister, mSpawnFlags_d, 0x10);
        BOTW_CHECK_OFFSET(WolfLinkAmiiboRegister, mTargetPos_d, 0x14);
    }
};
BOTW_CHECK_SIZE(WolfLinkAmiiboRegister, 0x18);

} // namespace uking::action
