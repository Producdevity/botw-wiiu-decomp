#include "Game/Actor/AI/aiHorseLoopTargetAndWaitAI.h"
#include "Game/Actor/Action/actionCommon.h"

#include <bit>
#include <cmath>
#include <cstring>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kHorseWaitMgrAddr = 0x1046d788u;
constexpr u32 kGlobalRandomAddr = 0x1046c948u;
constexpr u32 kWaitChildNameAddr = 0x102aa178u;

bool tryAcquireMgrLock(void* mgr) {
    auto* atomic_word = detail::fieldPtr<u32>(mgr, 0x10);
#if BOTW_GUEST_LAYOUT
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    return __atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                       __ATOMIC_RELAXED);
#else
    if (atomic_word == nullptr)
        return false;
    u32 expected = 0u;
    return __atomic_compare_exchange_n(atomic_word, &expected, 1u, false, __ATOMIC_ACQUIRE,
                                       __ATOMIC_RELAXED);
#endif
}

f32 nextRandomUnitF32() {
    const u32 r = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(kGlobalRandomAddr));
    const u32 bits = (r >> 9) | 0x3f800000u;
    f32 out = 0.0f;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

void resetWaitTimer(HorseLoopTargetAndWaitAI* self, f32 one_val) {
    const f32 min_wait = detail::readField<f32>(detail::readPtr(self, 0xf4), 0x0);
    const f32 max_wait = detail::readField<f32>(detail::readPtr(self, 0xf0), 0x0);
    const f32 diff = max_wait - min_wait;
    const f32 t = nextRandomUnitF32() - one_val;
    detail::writeField<f32>(self, 0xf8, std::fmaf(t, diff, min_wait));
}

} // namespace

void HorseLoopTargetAndWaitAI::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03894970u, this, params);
    detail::writeField<u8>(this, 0xfc, 0u);

    void* const mgr = detail::readGlobalPtr(kHorseWaitMgrAddr);
    if (mgr == nullptr) {
        botw::abi::call<void>(0x032d81b0u, this, 1u);
        return;
    }

    if (!tryAcquireMgrLock(mgr)) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr<const char>(0x102aa168u),
                              nullptr);
        return;
    }

    detail::writeField<u8>(this, 0xfc, detail::readField<u8>(this, 0xfc) | 1u);
    botw::abi::call<void>(0x032d81b0u, this, 1u);
}

void HorseLoopTargetAndWaitAI::calc_() {
    ksys::act::ai::ActionBase* const child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> child_name(child->getName());
    botw::GuestLocal<sead::SafeString> wait_name(
        sead::SafeString::fromGuestAddr(kWaitChildNameAddr));
    void* const mgr = detail::readGlobalPtr(kHorseWaitMgrAddr);
    const f32 one_val = detail::readGlobal<f32>(0x102aa170u);

    if (child_name->isEqual(*wait_name)) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0xf8),
                              detail::readGlobal<f32>(0x102aa174u));
        if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u) {
            if (child->callVirtual<u32>(0x34u) == 0u)
                return;
            if (!(detail::readField<f32>(this, 0xf8) < detail::readGlobal<f32>(0x102aa140u)))
                return;
        }

        if (mgr != nullptr && (detail::readField<u8>(this, 0xfc) & 1u) == 0u) {
            if (tryAcquireMgrLock(mgr)) {
                detail::writeField<u8>(this, 0xfc, detail::readField<u8>(this, 0xfc) | 1u);
                botw::abi::call<void>(0x032d81b0u, this, 0u);
                return;
            }
            if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u) {
                resetWaitTimer(this, one_val);
                return;
            }
            botw::abi::call<void>(0x037b8284u, this,
                                  detail::globalPtr<const char>(kWaitChildNameAddr), nullptr);
            return;
        }

        botw::abi::call<void>(0x032d81b0u, this, 0u);
        return;
    }

    if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u)
        return;

    const f32 roll = nextRandomUnitF32() - one_val;
    const f32 rate = detail::readField<f32>(detail::readPtr(this, 0xec), 0x0);
    if (roll < rate) {
        if (mgr != nullptr) {
            detail::writeField<u8>(this, 0xfc, detail::readField<u8>(this, 0xfc) & 0xfeu);
            detail::writeField<u32>(mgr, 0x10, 0u);
        }
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr<const char>(kWaitChildNameAddr),
                              nullptr);
        resetWaitTimer(this, one_val);
        return;
    }

    botw::abi::call<void>(0x032d81b0u, this, 0u);
}

bool HorseLoopTargetAndWaitAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901c4u, 0x10492d2cu, 0x102aa110u>,
        sead::RuntimeTypeInfo::TypeNode<0x104901c0u, 0x10492d28u, 0x102aa100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa0e0u>>(type);
}

BOTW_EXPORT(0x032d8154, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032d83ac, &HorseLoopTargetAndWaitAI::enter_);
BOTW_EXPORT(0x032d84bc, &HorseLoopTargetAndWaitAI::calc_);
BOTW_EXPORT(0x032d8c4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032d8c88, &aiPostLeave);
BOTW_EXPORT(0x032d8c94, &HorseLoopTargetAndWaitAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
