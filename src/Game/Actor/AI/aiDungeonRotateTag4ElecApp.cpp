// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTag4ElecApp.h"

namespace uking::ai {

bool DungeonRotateTag4ElecApp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb70u, 0x1048bb74u, 0x100e5b38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5b18u>>(type);
}

bool DungeonRotateTag4ElecApp::init_(sead::Heap* heap) { return true; }

void DungeonRotateTag4ElecApp::leave_() {}

void DungeonRotateTag4ElecApp::loadParams_() {
    getMapUnitParam(&mCtrlDgnRemainsElectricBodyPart_m, "CtrlDgnRemainsElectricBodyPart");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
}

BOTW_EXPORT(0x02588040, &DungeonRotateTag4ElecApp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02587794, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025877e8, &DungeonRotateTag4ElecApp::init_);
BOTW_EXPORT(0x02587c14, &DungeonRotateTag4ElecApp::leave_);
BOTW_EXPORT(0x02587c18, &DungeonRotateTag4ElecApp::loadParams_);

} // namespace uking::ai
