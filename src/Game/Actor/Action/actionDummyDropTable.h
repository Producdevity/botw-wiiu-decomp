// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DummyDropTable : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mDropTable_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DummyDropTable, mDropTable_m, 0x10); }
};
BOTW_CHECK_SIZE(DummyDropTable, 0x18);

} // namespace uking::action
