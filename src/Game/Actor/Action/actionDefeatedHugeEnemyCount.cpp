// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDefeatedHugeEnemyCount.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DefeatedHugeEnemyCount::loadParams_() { getDynamicParam(&mEnemyType_d, "EnemyType"); }

bool DefeatedHugeEnemyCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dc0u, 0x10487dc4u, 0x1002ef3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ef2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ef1cu>>(type);
}

void DefeatedHugeEnemyCount::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* gdm = detail::readGlobalPtr(0x1046d5b0u); gdm != nullptr) {
        const u32 enemy_type = static_cast<u32>(*detail::ptrOf(mEnemyType_d));
        static constexpr u8 kTypeToIdx[3] = {7u, 9u, 8u};
        const u32 flag_idx = (enemy_type < 3u) ? static_cast<u32>(kTypeToIdx[enemy_type]) : 7u;
        void* flags_base = detail::readPtr(detail::readPtr(gdm, 0x710), 0x0);
        const s32 offset = 0x1cc + static_cast<s32>((flag_idx < 15u ? flag_idx : 0u) * 4u);
        const u32 flag_id = detail::readField<u32>(flags_base, offset);
        if (enemy_type == 0u) {
            botw::abi::call<void>(0x02e180b0u, flag_id, 0u);
        } else if (enemy_type == 1u) {
            botw::abi::call<void>(0x02e18110u, flag_id, 0u);
        } else if (enemy_type == 2u) {
            botw::abi::call<void>(0x02e18170u, flag_id, 0u);
        }
    }
    detail::writeField<u8>(this, 0x14, static_cast<u8>(1u));
}

void DefeatedHugeEnemyCount::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x14);
    if (val_1 == 0) {
        detail::setFinished(this);
    }
    detail::writeField<u8>(this, 0x14, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0215124c, &DefeatedHugeEnemyCount::enter_);
BOTW_EXPORT(0x02151318, &DefeatedHugeEnemyCount::calc_);
BOTW_EXPORT(0x021511f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02151338, &DefeatedHugeEnemyCount::loadParams_);
BOTW_EXPORT(0x02151754, &DefeatedHugeEnemyCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
