// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCSalePictureReception : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mTableName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCSalePictureReception, mTableName_d, 0x10); }
};
BOTW_CHECK_SIZE(NPCSalePictureReception, 0x18);

} // namespace uking::action
