// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMagnetSubject.h"

namespace uking::action {

void PlayerMagnetSubject::loadParams_() { getStaticParam(&mDRCEnergy_s, "DRCEnergy"); }

BOTW_EXPORT(0x02cb1334, &PlayerMagnetSubject::loadParams_);

} // namespace uking::action
