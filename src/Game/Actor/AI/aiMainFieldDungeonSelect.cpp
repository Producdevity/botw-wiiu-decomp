#include "Game/Actor/AI/aiMainFieldDungeonSelect.h"

#include <array>
#include <utility>

namespace uking::ai {

namespace {

inline const char* dungeonCStr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const char>(guest_addr);
#else
    (void)guest_addr;
    return nullptr;
#endif
}

} // namespace

void MainFieldDungeonSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* current_stage = botw::abi::call<const sead::SafeString*>(0x02c4fe90u);
    botw::GuestLocal<sead::SafeString> stage_name(current_stage->cstr());

    const std::array<std::pair<u32, u32>, 5> rules = {{
        {0x1012618cu, 0x101261b0u},
        {0x1012616cu, 0x1012617cu},
        {0x101261c0u, 0x101261d0u},
        {0x10126198u, 0x101261e0u},
        {0x101261f0u, 0x101261a4u},
    }};

    for (const auto& [needle_addr, child_addr] : rules) {
        botw::GuestLocal<sead::SafeString> needle(sead::SafeString::fromGuestAddr(needle_addr));
        if (stage_name->findIndex(*needle) != -1) {
            botw::abi::call<void>(0x037b8284u, this, dungeonCStr(child_addr), nullptr);
            return;
        }
    }

    botw::abi::call<void>(0x037b8284u, this, dungeonCStr(0x101261b0u), nullptr);
}

bool MainFieldDungeonSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbf0u, 0x1048cbf4u, 0x1012615cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012614cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012613cu>>(type);
}

BOTW_EXPORT(0x0275d268, (&constructAiZero<MainFieldDungeonSelect, kAiCtor, 0x101261fcu>));
BOTW_EXPORT(0x0275d2cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275d328, &MainFieldDungeonSelect::enter_);
BOTW_EXPORT(0x0275dc10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275dc4c, &aiPostLeave);
BOTW_EXPORT(0x0275dc58, &MainFieldDungeonSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
