// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraTail.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyGlobalWords(void* base, s32 offset, u32 global_addr, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(global_addr + i * 4u));
    }
}

} // namespace

CameraTail* CameraTail::construct(CameraTail* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CameraTail*>(detail::allocObject(0x16cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101bc278u);
    detail::writeGuestPtr(self, 0x14, 0x101bc268u);

    botw::abi::call<void>(0x02beaf60u, detail::addOffset(self, 0x28));

    const u32 f_val_bits = detail::readGlobal<u32>(0x101bc10cu);
    detail::writeField<u32>(self, 0x70, f_val_bits);
    copyGlobalWords(self, 0x74, 0x10549dd0u, 3u);
    copyGlobalWords(self, 0x80, 0x10549dd0u, 3u);
    for (s32 off = 0x8c; off <= 0xd0; off += 4)
        detail::writeField<u32>(self, off, f_val_bits);

    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0xd4));

    const u32 u_val_bits = detail::readGlobal<u32>(0x101bc104u);
    detail::writeField<u32>(self, 0xec, u_val_bits);
    detail::writeField<u32>(self, 0xf0, u_val_bits);
    for (s32 off = 0xf4; off <= 0x104; off += 4)
        detail::writeField<u32>(self, off, f_val_bits);

    copyGlobalWords(self, 0x108, 0x10549810u, 9u);

    const f32 angle =
        botw::abi::call<f32>(0x02e5527cu, static_cast<f64>(detail::bitsToFloat(f_val_bits)));
    detail::writeField<f32>(self, 0x12c, angle);
    for (s32 off = 0x130; off <= 0x160; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x164, u_val_bits);
    detail::writeField<u8>(self, 0x168, 0u);
    detail::writeField<u8>(self, 0x169, 2u);
    return self;
}

bool CameraTail::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcd4u, 0x10490620u, 0x101bc144u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bc134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bc124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bc114u>>(type);
}

BOTW_EXPORT(0x02beb080, &CameraTail::construct);
BOTW_EXPORT(0x02bef69c, &CameraTail::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
