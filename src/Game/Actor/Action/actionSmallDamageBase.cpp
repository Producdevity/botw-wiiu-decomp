// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageBase.h"

namespace uking::action {

bool SmallDamageBase::isChangeable() const { return true; }

BOTW_EXPORT(0x022465f4, &SmallDamageBase::isChangeable);

} // namespace uking::action
