// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaActorObserveByGroup : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ObserveDelegate {
        gptr<AreaActorObserveByGroup> mObject{};
        ksys::act::ai::GhsPmf mMethod{};
        BOTW_PAD(0x0c, 0x04);
    };
    BOTW_CHECK_SIZE(ObserveDelegate, 0x10);

    BOTW_PAD(0x10, 0x28);
    ObserveDelegate mCallbacks[5]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AreaActorObserveByGroup, mCallbacks, 0x38); }
};
BOTW_CHECK_SIZE(AreaActorObserveByGroup, 0x88);

} // namespace uking::action
