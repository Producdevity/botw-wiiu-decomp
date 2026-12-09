// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBulletVertivalRotateOwner.h"

namespace uking::action {

void BulletVertivalRotateOwner::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotSpdAccRatio_s, "RotSpdAccRatio");
    getStaticParam(&mOffsetY_s, "OffsetY");
}

BOTW_EXPORT(0x0212fd88, &BulletVertivalRotateOwner::loadParams_);

} // namespace uking::action
