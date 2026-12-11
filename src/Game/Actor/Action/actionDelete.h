// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Delete : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mDeleteType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(Delete, mDeleteType_s, 0x10); }
};
BOTW_CHECK_SIZE(Delete, 0x14);

} // namespace uking::action
