// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandField.h"

namespace uking::action {

void ForkEmitExpandField::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mCutGrassType_s, "CutGrassType");
    getStaticParam(&mAtTarget_s, "AtTarget");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorPowerScale_s, "ActorPowerScale");
    getStaticParam(&mIsUseAtCollision_s, "IsUseAtCollision");
    getStaticParam(&mPartsKey_s, "PartsKey");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getStaticParam(&mAtDirType_s, "AtDirType");
}

BOTW_EXPORT(0x02200044, &ForkEmitExpandField::loadParams_);

} // namespace uking::action
