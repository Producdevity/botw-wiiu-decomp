// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraMotorcycle.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

void initFixedList(void* base, s32 offset, u32 count, u32 node_stride) {
    void* list = detail::addOffset(base, offset);
    const u32 list_addr = detail::guestAddrOf(list);
    detail::writeField<u32>(list, 0x0, list_addr);
    detail::writeField<u32>(list, 0x4, list_addr);
    detail::writeField<u32>(list, 0x8, 0u);

    const u32 nodes_addr = detail::guestAddrOf(detail::addOffset(list, 0x18));
    detail::writeField<u32>(list, 0x0c, nodes_addr);
    for (u32 i = 0; i + 1 < count; ++i) {
        const s32 cur_off = 0x18 + static_cast<s32>(i * node_stride);
        detail::writeField<u32>(list, cur_off, nodes_addr + (i + 1u) * node_stride);
    }
    detail::writeField<u32>(list, 0x18 + static_cast<s32>((count - 1u) * node_stride), 0u);
    detail::writeField<u32>(list, 0x10, nodes_addr);
    detail::writeField<u32>(list, 0x14, count);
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

CameraMotorcycle* CameraMotorcycle::construct(CameraMotorcycle* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CameraMotorcycle*>(detail::allocObject(0x3b0u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101bb2e0u);
    detail::writeGuestPtr(self, 0x14, 0x101bb2d0u);

    for (s32 off = 0x28; off < 0x108; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }

    const f32 f_val = detail::readGlobal<f32>(0x101bad4cu);
    detail::writeField<f32>(self, 0x108, f_val);
    detail::writeField<f32>(self, 0x10c, f_val);
    initAngleVecBlock(self, 0x110, f_val);
    initAngleVecBlock(self, 0x12c, f_val);
    initAngleVecBlock(self, 0x148, f_val);
    detail::writeField<f32>(self, 0x164, f_val);
    detail::writeField<f32>(self, 0x168, f_val);
    detail::writeField<f32>(self, 0x16c, f_val);
    detail::writeField<f32>(self, 0x170, f_val);
    detail::writeField<u8>(self, 0x174, 0u);

    copyMatrix34fIdent(self, 0x178);
    copyMatrix34fIdent(self, 0x1a8);
    copyMatrix34fIdent(self, 0x1d8);
    copyVec3Global(self, 0x208, 0x10549dd0u);
    detail::writeField<f32>(self, 0x214, f_val);
    detail::writeField<f32>(self, 0x218, f_val);
    detail::writeField<f32>(self, 0x21c, f_val);
    detail::writeField<f32>(self, 0x220, f_val);

    initFixedList(self, 0x224, 3u, 0x18u);
    initFixedList(self, 0x284, 3u, 0x3cu);
    copyMatrix34fIdent(self, 0x350);

    detail::writeField<f32>(self, 0x380, f_val);
    detail::writeField<f32>(self, 0x384, f_val);
    detail::writeField<f32>(self, 0x388, f_val);
    detail::writeField<f32>(self, 0x38c, f_val);
    detail::writeField<u8>(self, 0x390, 0u);
    detail::writeField<f32>(self, 0x394, f_val);
    detail::writeField<u8>(self, 0x398, 0u);
    detail::writeField<f32>(self, 0x39c, f_val);
    detail::writeField<u8>(self, 0x3a0, 0u);
    detail::writeField<u32>(self, 0x3a4, 0u);
    detail::writeField<f32>(self, 0x3a8, f_val);
    detail::writeField<u32>(self, 0x3ac, detail::readGlobal<u32>(0x101bad48u));
    return self;
}

bool CameraMotorcycle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcb0u, 0x10490610u, 0x101bad90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bad80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bad60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bad50u>>(type);
}

BOTW_EXPORT(0x02bd99a4, &CameraMotorcycle::construct);
BOTW_EXPORT(0x02be1078, &CameraMotorcycle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
