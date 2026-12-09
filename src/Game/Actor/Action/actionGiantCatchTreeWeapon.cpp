// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantCatchTreeWeapon.h"

namespace uking::action {

void GiantCatchTreeWeapon::loadParams_() {
    botw::abi::call<void>(0x02134becu, this); // base::loadParams_
    getStaticParam(&mCatchPosOffset_s, "CatchPosOffset");
}

BOTW_EXPORT(0x0225a1f4, &GiantCatchTreeWeapon::loadParams_);

} // namespace uking::action
