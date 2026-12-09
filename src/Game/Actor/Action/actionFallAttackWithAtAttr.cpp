// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFallAttackWithAtAttr.h"

namespace uking::action {

void FallAttackWithAtAttr::loadParams_() {
    botw::abi::call<void>(0x021cffb4u, this); // base::loadParams_
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtAttrNoWeapon_s, "AtAttrNoWeapon");
}

BOTW_EXPORT(0x0207a758, &FallAttackWithAtAttr::loadParams_);

} // namespace uking::action
