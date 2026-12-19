// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void initAngleVec3(void* base, s32 offset, f32 f_val) {
    detail::writeField<f32>(base, offset + 0x0, f_val);
    detail::writeField<f32>(base, offset + 0x4,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
    detail::writeField<f32>(base, offset + 0x8,
                            botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(f_val)));
}

} // namespace

CameraEventMove* CameraEventMove::construct(CameraEventMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CameraEventMove*>(detail::allocObject(0x21cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101b672cu);
    detail::writeGuestPtr(self, 0x14, 0x101b671cu);

    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x28));
    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x60));
    botw::abi::call<void>(0x02e53680u, detail::fieldPtr(self, 0x98));
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0xd0));
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0xdc));

    copyMatrix34fIdent(self, 0xe8);
    copyMatrix34fIdent(self, 0x118);
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x148 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    copyMatrix34fIdent(self, 0x154);

    const u32 u_val = detail::readGlobal<u32>(0x101b65d0u);
    const f32 f_val = detail::readGlobal<f32>(0x101b65d4u);
    detail::writeField<u32>(self, 0x184, 0u);
    detail::writeField<u32>(self, 0x188, u_val);
    initAngleVec3(self, 0x18c, f_val);
    initAngleVec3(self, 0x198, f_val);
    detail::writeField<f32>(self, 0x1a4, f_val);

    botw::abi::call<void>(0x02c11290u, detail::fieldPtr(self, 0x1a8));
    for (s32 off = 0x1c0; off <= 0x1dc; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x1e0, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1e4, 0x10263910u);
    for (s32 off = 0x1e8; off <= 0x210; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeField<u8>(self, 0x214, 0u);
    detail::writeField<u8>(self, 0x215, 0u);
    detail::writeField<u8>(self, 0x216, 0u);
    detail::writeField<u8>(self, 0x217, 2u);
    detail::writeField<u8>(self, 0x218, 1u);
    detail::writeField<u8>(self, 0x219, 1u);
    return self;
}

bool CameraEventMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc30u, 0x10490594u, 0x101b65c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b65b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b65a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b6580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b6570u>>(type);
}

BOTW_EXPORT(0x02baf768, &CameraEventMove::construct);
BOTW_EXPORT(0x02bb3d6c, &CameraEventMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
