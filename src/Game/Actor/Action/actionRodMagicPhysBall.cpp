// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBall.h"

namespace uking::action {

void RodMagicPhysBall::loadParams_() {
    botw::abi::call<void>(0x021405e4u, this); // base::loadParams_
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mChemicalType_s, "ChemicalType");
    getStaticParam(&mBgCheckHeight_s, "BgCheckHeight");
}

BOTW_EXPORT(0x0238f5bc, &RodMagicPhysBall::loadParams_);

} // namespace uking::action
