// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBallDivision.h"

namespace uking::action {

void RodMagicPhysBallDivision::loadParams_() {
    botw::abi::call<void>(0x0238f5bcu, this); // uking::action::RodMagicPhysBall::loadParams_
    getStaticParam(&mDivNum_s, "DivNum");
    getStaticParam(&mDivDist_s, "DivDist");
    getStaticParam(&mDivAngle_s, "DivAngle");
    getStaticParam(&mChildName_s, "ChildName");
}

BOTW_EXPORT(0x02390940, &RodMagicPhysBallDivision::loadParams_);

} // namespace uking::action
