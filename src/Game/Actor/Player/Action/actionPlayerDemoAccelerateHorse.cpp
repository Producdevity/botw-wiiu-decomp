// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoAccelerateHorse.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void ensureHorseGaitTableInitialized() {
    if (detail::readGlobal<u32>(0x104862f8u) != 0u)
        return;

    detail::writeGlobal<u32>(0x10489470u, 0u);
    detail::writeGlobal<u32>(0x10489474u, 0u);
    detail::writeGlobal<u32>(0x104862f8u, 1u);
    void* lock = botw::abi::call<void*>(0x030ac77cu);
    botw::abi::call<void>(0x030bb668u, lock);
    if (detail::readGlobal<u32>(0x10489474u) == 0u) {
        if (detail::readGlobal<u32>(0x104862f4u) == 0u) {
            detail::writeGlobal<u32>(0x10489458u, 0u);
            detail::writeGlobal<u32>(0x1048945cu, 1u);
            detail::writeGlobal<u32>(0x10489460u, 3u);
            detail::writeGlobal<u32>(0x10489464u, 0xffffffffu);
            detail::writeGlobal<u32>(0x10489468u, 0xfffffffcu);
            detail::writeGlobal<u32>(0x1048946cu, 0xfffffffeu);
            detail::writeGlobal<u32>(0x104862f4u, 1u);
        }
        detail::writeGlobal<u32>(0x10489474u, 0x10489458u);
        detail::writeGlobal<u32>(0x10489470u, 6u);
    }
    botw::abi::call<void>(0x030bb69cu, lock);
}

} // namespace

void PlayerDemoAccelerateHorse::calc_() {
    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
        0u) {
        setFinished();
    }

    const f32 accel_frame = static_cast<f32>(*detail::ptrOf(mInputAccelerateFrame_s));
    if (botw::abi::call<u32>(0x0370e3f4u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u,
                             accel_frame) == 0u) {
        return;
    }

    void* horse = botw::abi::call<void*>(0x0330c2b0u, detail::ptrOf(mActor));
    if (horse == nullptr)
        return;

    void* horse_ctrl = detail::vcallAt<void*>(horse, 0xe8, 0x41c);
    if (horse_ctrl == nullptr)
        return;

    ensureHorseGaitTableInitialized();

    const s32 count = detail::readGlobal<s32>(0x10489470u);
    u32 matched_idx = 0xffffffffu;
    if (count > 0) {
        const u32 table_addr = detail::readGlobal<u32>(0x10489474u);
        const u32 ucount = static_cast<u32>(count);
        for (u32 i = 0; i < ucount; ++i) {
            const u32 elem_addr = (i < ucount) ? (table_addr + i * 4u) : table_addr;
            if (detail::readGlobal<s32>(elem_addr) == 3) {
                matched_idx = i;
                break;
            }
        }
    }
    if (matched_idx == 0xffffffffu)
        matched_idx = 0u;

    ensureHorseGaitTableInitialized();

    const u32 final_count = detail::readGlobal<u32>(0x10489470u);
    const u32 final_table_addr = detail::readGlobal<u32>(0x10489474u);
    const u32 elem_addr =
        (matched_idx < final_count) ? (final_table_addr + matched_idx * 4u) : final_table_addr;
    const u32 gait_val = detail::readGlobal<u32>(elem_addr);
    detail::writeField<u8>(horse_ctrl, 0x1e4, static_cast<u8>(gait_val & 0xffu));

#if BOTW_GUEST_LAYOUT
    auto* flag_word = detail::fieldPtr<u32>(horse_ctrl, 0x108);
    constexpr u32 kBeBit2 = std::endian::native == std::endian::little ? 0x04000000u : 0x00000004u;
    __atomic_fetch_or(flag_word, kBeBit2, __ATOMIC_SEQ_CST);
#else
    detail::writeField<u32>(horse_ctrl, 0x108, detail::readField<u32>(horse_ctrl, 0x108) | 4u);
#endif
}

void PlayerDemoAccelerateHorse::loadParams_() {
    getStaticParam(&mInputAccelerateFrame_s, "InputAccelerateFrame");
    getStaticParam(&mASName_s, "ASName");
}

bool PlayerDemoAccelerateHorse::init_(sead::Heap* heap) { return true; }

void PlayerDemoAccelerateHorse::leave_() {}

bool PlayerDemoAccelerateHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048febcu, 0x10490f60u, 0x101cc668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc648u>>(type);
}

BOTW_EXPORT(0x02c7c588, &PlayerDemoAccelerateHorse::calc_);
BOTW_EXPORT(0x02c7c9cc, &PlayerDemoAccelerateHorse::loadParams_);

BOTW_EXPORT(0x02c7c448, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c7c49c, &PlayerDemoAccelerateHorse::init_);
BOTW_EXPORT(0x02c7c9c8, &PlayerDemoAccelerateHorse::leave_);
BOTW_EXPORT(0x02c7cb20, &PlayerDemoAccelerateHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
