// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionSystemApplyEnvSetAction.h"

namespace uking::action {

void SystemApplyEnvSetAction::loadParams_() { getDynamicParam(&mEnvSetName_d, "EnvSetName"); }

BOTW_EXPORT(0x0338e3b8, &SystemApplyEnvSetAction::loadParams_);

} // namespace uking::action
