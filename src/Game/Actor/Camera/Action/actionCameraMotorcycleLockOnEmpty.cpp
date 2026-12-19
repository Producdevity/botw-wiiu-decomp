// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraMotorcycleLockOnEmpty.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(global_addr + i * 4u));
    }
}

void initAngleVecBlock(void* base, s32 offset, f32 f_val) {
    detail::writeField<f32>(base, offset + 0x00,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
    detail::writeField<f32>(base, offset + 0x04,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
    detail::writeField<f32>(base, offset + 0x08, f_val);
    copyVec3Global(base, offset + 0x0c, 0x10549dd0u);
    detail::writeField<f32>(base, offset + 0x18, f_val);
}

} // namespace

CameraMotorcycleLockOnEmpty*
CameraMotorcycleLockOnEmpty::construct(CameraMotorcycleLockOnEmpty* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CameraMotorcycleLockOnEmpty*>(detail::allocObject(0x118u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101bb690u);
    detail::writeGuestPtr(self, 0x14, 0x101bb680u);

    for (s32 off = 0x28; off < 0x84; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const f32 f_val = detail::readGlobal<f32>(0x101bb434u);
    detail::writeField<f32>(self, 0x84, f_val);
    initAngleVecBlock(self, 0x88, f_val);
    initAngleVecBlock(self, 0xa4, f_val);
    initAngleVecBlock(self, 0xc0, f_val);
    detail::writeField<f32>(self, 0xdc, f_val);

    detail::writeField<u8>(self, 0xe0, 0u);
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, 0xe4 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    detail::writeField<f32>(self, 0x114, f_val);
    return self;
}

bool CameraMotorcycleLockOnEmpty::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcb4u, 0x10490614u, 0x101bb478u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bb468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bb448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bb438u>>(type);
}

BOTW_EXPORT(0x02be1174, &CameraMotorcycleLockOnEmpty::construct);
BOTW_EXPORT(0x02be4274, &CameraMotorcycleLockOnEmpty::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
