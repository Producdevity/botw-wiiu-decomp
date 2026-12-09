// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLyzalfosFlame.h"

namespace uking::action {

void LyzalfosFlame::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mLengthFrame_s, "LengthFrame");
    getStaticParam(&mAtResetTime_s, "AtResetTime");
    getStaticParam(&mAtChaseFrame_s, "AtChaseFrame");
    getStaticParam(&mBindGrabNodeIdx_s, "BindGrabNodeIdx");
    getStaticParam(&mChaseMax_s, "ChaseMax");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getStaticParam(&mOffsetRot_s, "OffsetRot");
}

BOTW_EXPORT(0x022f18f8, &LyzalfosFlame::loadParams_);

} // namespace uking::action
