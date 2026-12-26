// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ObjBoardWoodTriangle01 : public ksys::act::ai::Action {
  public:
    static ObjBoardWoodTriangle01* construct(ObjBoardWoodTriangle01* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(ObjBoardWoodTriangle01, 0x10);

} // namespace uking::action
