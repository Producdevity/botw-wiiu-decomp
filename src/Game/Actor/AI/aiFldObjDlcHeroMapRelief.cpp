// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFldObjDlcHeroMapRelief.h"

namespace uking::ai {

bool FldObjDlcHeroMapRelief::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf94u, 0x1048bf98u, 0x100f7188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7168u>>(type);
}

bool FldObjDlcHeroMapRelief::init_(sead::Heap* heap) { return true; }

void FldObjDlcHeroMapRelief::enter_(ksys::act::ai::InlineParamPack* params) {}

void FldObjDlcHeroMapRelief::leave_() {}

void FldObjDlcHeroMapRelief::loadParams_() {
    getMapUnitParam(&mOpenFlag_m, "OpenFlag");
    getMapUnitParam(&mClearFlag_m, "ClearFlag");
}

BOTW_EXPORT(0x026156b8, &FldObjDlcHeroMapRelief::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261540c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02615460, &FldObjDlcHeroMapRelief::init_);
BOTW_EXPORT(0x02615468, &FldObjDlcHeroMapRelief::enter_);
BOTW_EXPORT(0x0261556c, &FldObjDlcHeroMapRelief::leave_);
BOTW_EXPORT(0x02615570, &FldObjDlcHeroMapRelief::loadParams_);

} // namespace uking::ai
