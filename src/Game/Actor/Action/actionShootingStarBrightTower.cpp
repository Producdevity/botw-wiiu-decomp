// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootingStarBrightTower.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ShootingStarBrightTower* ShootingStarBrightTower::construct(ShootingStarBrightTower* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = static_cast<ShootingStarBrightTower*>(detail::allocObject(0x80u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1009dd04u);
    for (s32 off = 0x18; off < 0x28; off += 4)
        detail::writeField<u32>(self, off, 0u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x28));

    const u32 zero_vec_x = detail::readGlobal<u32>(0x10549dd0u);
    const u32 zero_vec_y = detail::readGlobal<u32>(0x10549dd4u);
    const u32 zero_vec_z = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(self, 0x30, zero_vec_x);
    detail::writeField<u32>(self, 0x34, zero_vec_y);
    detail::writeField<u32>(self, 0x38, zero_vec_z);

    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, 0x3c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }

    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x1009dca0u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x1009dca4u));
    return self;
}

bool ShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5e8u, 0x1048a5e4u, 0x1009dc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009dc70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009dc60u>>(type);
}

bool ShootingStarBrightTower::init_(sead::Heap* heap) { return true; }

void ShootingStarBrightTower::loadParams_() {
    getStaticParam(&mDisappearDistance_s, "DisappearDistance");
    getDynamicParam(&mHitGroundAngle_d, "HitGroundAngle");
}

BOTW_EXPORT(0x023b0d98, &ShootingStarBrightTower::construct);
BOTW_EXPORT(0x023b1c68, &ShootingStarBrightTower::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b0f18, &ShootingStarBrightTower::init_);
BOTW_EXPORT(0x023b17fc, &ShootingStarBrightTower::loadParams_);

} // namespace uking::action
