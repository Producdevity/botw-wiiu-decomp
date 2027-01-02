// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ItemAmiiboCreateFromDropTable : public ksys::act::ai::Action {
  public:
    static ItemAmiiboCreateFromDropTable* construct(ItemAmiiboCreateFromDropTable* self,
                                                    const InitArg* arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(ItemAmiiboCreateFromDropTable, 0x10);

} // namespace uking::action
