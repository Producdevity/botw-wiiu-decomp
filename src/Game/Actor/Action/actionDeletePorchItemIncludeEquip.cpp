// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeletePorchItemIncludeEquip.h"

namespace uking::action {

void DeletePorchItemIncludeEquip::loadParams_() {
    getDynamicParam(&mDeleteNum_d, "DeleteNum");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

BOTW_EXPORT(0x0215274c, &DeletePorchItemIncludeEquip::loadParams_);

} // namespace uking::action
