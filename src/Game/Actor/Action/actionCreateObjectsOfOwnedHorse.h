// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateObjectsOfOwnedHorse : public ksys::act::ai::Action {
  public:
    static CreateObjectsOfOwnedHorse* construct(CreateObjectsOfOwnedHorse* self,
                                                const InitArg* arg);

    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mHorseReinsActorName_d{};
    sead::SafeString mHorseSaddleActorName_d{};
    sead::SafeString mHorseManeActorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateObjectsOfOwnedHorse, mHorseReinsActorName_d, 0x10);
        BOTW_CHECK_OFFSET(CreateObjectsOfOwnedHorse, mHorseSaddleActorName_d, 0x18);
        BOTW_CHECK_OFFSET(CreateObjectsOfOwnedHorse, mHorseManeActorName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(CreateObjectsOfOwnedHorse, 0x28);

} // namespace uking::action
