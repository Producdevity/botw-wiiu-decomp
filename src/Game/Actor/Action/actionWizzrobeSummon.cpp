// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeSummon.h"

namespace uking::action {

void WizzrobeSummon::loadParams_() {
    botw::abi::call<void>(0x0243a438u, this); // base::loadParams_
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mWeaponIndex_s, "WeaponIndex");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
}

BOTW_EXPORT(0x0246b2e4, &WizzrobeSummon::loadParams_);

} // namespace uking::action
