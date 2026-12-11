// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTag4ElecApp.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DungeonRotateTag4ElecApp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb70u, 0x1048bb74u, 0x100e5b38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5b18u>>(type);
}

bool DungeonRotateTag4ElecApp::init_(sead::Heap* heap) { return true; }

void DungeonRotateTag4ElecApp::calc_() {
    void* child = vcallSelf<void*, 0xd4u>(this);
    const u32 bodyPart =
        static_cast<u32>(static_cast<s32>(*rawPtr(mCtrlDgnRemainsElectricBodyPart_m)));
    static constexpr u8 kPartTable[3] = {24u, 25u, 26u};
    const s32 partIdx = (bodyPart <= 2u) ? static_cast<s32>(kPartTable[bodyPart]) : -1;

    if (botw::abi::call<u32>(0x0307b82cu, partIdx) != 0) {
        if (botw::abi::call<u32>(0x0307b86cu, partIdx) != 0) {
            mNextDir = 0u;
            mTargetAngleDeg = 0.0f;
        } else if (botw::abi::call<u32>(0x0307b8acu, partIdx) != 0) {
            mNextDir = 1u;
            mTargetAngleDeg = 90.0f;
        } else if (botw::abi::call<u32>(0x0307b8f0u, partIdx) != 0) {
            mNextDir = 2u;
            mTargetAngleDeg = 180.0f;
        } else if (botw::abi::call<u32>(0x0307b934u, partIdx) != 0) {
            mNextDir = 3u;
            mTargetAngleDeg = -90.0f;
        }

        if (static_cast<u32>(mCurrentDir) != static_cast<u32>(mNextDir))
            botw::abi::call<void>(0x025879d4u, this);
        return;
    }

    if (virtualCall<u32>(child, 0x0cu, 4) != 0 || virtualCall<u32>(child, 0x0cu, 3) != 0)
        botw::abi::call<void>(0x025878b8u, this);
}

void DungeonRotateTag4ElecApp::leave_() {}

void DungeonRotateTag4ElecApp::loadParams_() {
    getMapUnitParam(&mCtrlDgnRemainsElectricBodyPart_m, "CtrlDgnRemainsElectricBodyPart");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
}

BOTW_EXPORT(0x02588040, &DungeonRotateTag4ElecApp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02587794, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025877e8, &DungeonRotateTag4ElecApp::init_);
BOTW_EXPORT(0x02587a88, &DungeonRotateTag4ElecApp::calc_);
BOTW_EXPORT(0x02587c14, &DungeonRotateTag4ElecApp::leave_);
BOTW_EXPORT(0x02587c18, &DungeonRotateTag4ElecApp::loadParams_);

} // namespace uking::ai
