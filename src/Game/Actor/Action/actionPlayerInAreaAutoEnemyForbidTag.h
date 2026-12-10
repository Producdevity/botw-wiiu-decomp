// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerInAreaAutoEnemyForbidTag : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mNonAutoPlacementAnimal_m{};
    gptr<const be<bool>> mNonAutoPlacementBird_m{};
    gptr<const be<bool>> mNonAutoPlacementEnemy_m{};
    gptr<const be<bool>> mNonAutoPlacementFish_m{};
    gptr<const be<bool>> mNonAutoPlacementInsect_m{};
    gptr<const be<bool>> mNonAutoPlacementMaterial_m{};
    gptr<const be<bool>> mNonEnemySearchPlayer_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementAnimal_m, 0x10);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementBird_m, 0x14);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementEnemy_m, 0x18);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementFish_m, 0x1c);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementInsect_m, 0x20);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonAutoPlacementMaterial_m, 0x24);
        BOTW_CHECK_OFFSET(PlayerInAreaAutoEnemyForbidTag, mNonEnemySearchPlayer_m, 0x28);
    }
};
BOTW_CHECK_SIZE(PlayerInAreaAutoEnemyForbidTag, 0x2c);

} // namespace uking::action
