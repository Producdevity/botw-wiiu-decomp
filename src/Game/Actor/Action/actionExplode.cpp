// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExplode.h"

namespace uking::action {

void Explode::loadParams_() {
    getStaticParam(&mSizeUpTime_s, "SizeUpTime");
    getStaticParam(&mExplodeTime_s, "ExplodeTime");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mUseDefaultEffect_s, "UseDefaultEffect");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsDamageGuarantee_s, "IsDamageGuarantee");
    getStaticParam(&mIsVanish_s, "IsVanish");
}

BOTW_EXPORT(0x021ccea8, &Explode::loadParams_);

} // namespace uking::action
