// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerPlayASAdapt : public ksys::act::ai::Action {
  public:
    static PlayerPlayASAdapt* construct(PlayerPlayASAdapt* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x68]{};
    gptr<be<bool>> mIsOneTimeEndKeep_d{};
    gptr<be<bool>> mNoErrorCheck_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerPlayASAdapt, mIsOneTimeEndKeep_d, 0x78);
        BOTW_CHECK_OFFSET(PlayerPlayASAdapt, mNoErrorCheck_d, 0x7c);
    }
};
BOTW_CHECK_SIZE(PlayerPlayASAdapt, 0x80);

} // namespace uking::action
