// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPreductVacuumBurstShoot.h"

namespace uking::action {

void PreductVacuumBurstShoot::loadParams_() {
    botw::abi::call<void>(0x022a0ad8u, this); // base::loadParams_
    getStaticParam(&mBulletOffset_s, "BulletOffset");
    getStaticParam(&mPartsKey2_s, "PartsKey2");
    getStaticParam(&mPartsKey3_s, "PartsKey3");
}

BOTW_EXPORT(0x02362514, &PreductVacuumBurstShoot::loadParams_);

} // namespace uking::action
