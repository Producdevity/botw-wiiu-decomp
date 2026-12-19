// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAlertNearbyEnemies.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

AlertNearbyEnemies* AlertNearbyEnemies::construct(AlertNearbyEnemies* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AlertNearbyEnemies*>(detail::allocObject(0x94u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0235722cu, self,
                          arg); // uking::action::PlayASForAnimalUnit::PlayASForAnimalUnit
    detail::writeGuestPtr(self, 0x0c, 0x100167d0u);

    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x44, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x48, 0x08000006u);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeGuestPtr(self, 0x50, 0x10016764u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x60));
    detail::writeField<u32>(self, 0x6c, 0x7fffffffu);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x80, 0u);
    detail::writeField<u32>(self, 0x84, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1001678cu);
    detail::writeField<u32>(self, 0x88, f_val);
    detail::writeField<u32>(self, 0x8c, f_val);
    detail::writeField<u32>(self, 0x90, f_val);
    return self;
}

void AlertNearbyEnemies::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAlertRange_s, "AlertRange");
    getStaticParam(&mAlertTime_s, "AlertTime");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mUseNoise_s, "UseNoise");
}

bool AlertNearbyEnemies::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048736cu, 0x10487370u, 0x1001677cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1001672cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1001671cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100166fcu>>(type);
}

bool AlertNearbyEnemies::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}

BOTW_EXPORT(0x020bed44, &AlertNearbyEnemies::construct);
BOTW_EXPORT(0x020bef94, &AlertNearbyEnemies::init_);
BOTW_EXPORT(0x020bf33c, &AlertNearbyEnemies::loadParams_);

BOTW_EXPORT(0x020bf4ec, &AlertNearbyEnemies::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
