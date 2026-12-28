// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossCreateChildDevice : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsCreateA_d{};
    gptr<be<bool>> mIsCreateB_d{};
    gptr<be<bool>> mIsCreateC_d{};
    gptr<be<bool>> mIsCreateD_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossCreateChildDevice, mIsCreateA_d, 0x10);
        BOTW_CHECK_OFFSET(SiteBossCreateChildDevice, mIsCreateB_d, 0x14);
        BOTW_CHECK_OFFSET(SiteBossCreateChildDevice, mIsCreateC_d, 0x18);
        BOTW_CHECK_OFFSET(SiteBossCreateChildDevice, mIsCreateD_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(SiteBossCreateChildDevice, 0x20);

} // namespace uking::action
