// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpBase.h"

namespace uking::action {

void GetUpBase::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRootOffset_s, "RootOffset");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

BOTW_EXPORT(0x02255ebc, &GetUpBase::loadParams_);

} // namespace uking::action
