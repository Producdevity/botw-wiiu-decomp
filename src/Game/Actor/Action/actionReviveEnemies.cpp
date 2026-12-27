// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReviveEnemies.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

template <u32 GuestAddr> bool matchesReviveEnemyType(const sead::SafeString& type_name) {
    botw::GuestLocal<sead::SafeString> target(botw::global_ptr_at<const char, GuestAddr>());
    return type_name.isEqual(*target);
}

bool isReviveEnemyType(const sead::SafeString& type_name) {
    return matchesReviveEnemyType<0x10096290u>(type_name) ||
           matchesReviveEnemyType<0x100962b4u>(type_name) ||
           matchesReviveEnemyType<0x100962c0u>(type_name) ||
           matchesReviveEnemyType<0x100962a0u>(type_name) ||
           matchesReviveEnemyType<0x100962ccu>(type_name) ||
           matchesReviveEnemyType<0x100962d8u>(type_name) ||
           matchesReviveEnemyType<0x100962e4u>(type_name) ||
           matchesReviveEnemyType<0x100962f0u>(type_name) ||
           matchesReviveEnemyType<0x100962fcu>(type_name) ||
           matchesReviveEnemyType<0x10096298u>(type_name);
}

} // namespace

bool ReviveEnemies::oneShot_() {
    u8* mgr = detail::readPtr<u8>(detail::readGlobalPtr<u8>(0x1047c318u), 0x11c);
    botw::abi::call<void>(0x030bc45cu, detail::fieldPtr(mgr, 0x10));

    const s32 num_groups = botw::abi::call<s32>(0x03148d6cu, mgr);
    for (s32 i = 0; i < num_groups; ++i) {
        const s32 num_entries = botw::abi::call<s32>(0x03143880u, mgr, i);
        for (s32 j = 0; j < num_entries; ++j) {
            u8* entry = botw::abi::call<u8*>(0x0314240cu, mgr, i, j);
            if (!entry) {
                continue;
            }

            const u16 idx = detail::readField<u16>(entry, 0x4);
            u8* slot = detail::fieldPtr<u8>(mgr, 0x2d0);
            if (idx < 6000u) {
                slot = detail::fieldPtr<u8>(slot, static_cast<s32>(static_cast<u32>(idx) * 0x124u));
            }

            botw::GuestLocal<gptr<const char>> out_name;
            *out_name = nullptr;
            detail::vcallAt<void>(detail::fieldPtr(slot, 0xd8), 0x4, 0x1c);
            if (botw::abi::call<u32>(0x0310f1a0u, detail::readGlobalPtr<u8>(0x1046ca84u),
                                     out_name.ptr(),
                                     detail::readPtr<const char>(slot, 0xd8)) != 0u) {
                botw::GuestLocal<sead::SafeString> type_name(*out_name);
                if (isReviveEnemyType(*type_name)) {
                    botw::abi::call<void>(0x0313b9e8u, entry, 0u);
                }
            }
        }
    }

    botw::abi::call<void>(0x030bc4c4u, detail::fieldPtr(mgr, 0x10));
    return true;
}

bool ReviveEnemies::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a350u, 0x1048a354u, 0x10096280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096260u>>(type);
}

BOTW_EXPORT(0x0238a534, &constructAction<ReviveEnemies, 0x10096310u>);
BOTW_EXPORT(0x0238a598, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238a5ec, &ReviveEnemies::oneShot_);
BOTW_EXPORT(0x0238ad90, &ReviveEnemies::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
