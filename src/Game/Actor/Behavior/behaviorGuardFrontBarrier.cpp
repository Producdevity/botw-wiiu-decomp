// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGuardFrontBarrier.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::behavior {

namespace {

struct MtxBuf {
    u8 data[0x34u]{};
};
BOTW_CHECK_SIZE(MtxBuf, 0x34u);

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

} // namespace

void GuardFrontBarrier::destroy(GuardFrontBarrier* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029e47d8u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GuardFrontBarrier::updateBarrier(u32 base_fn) {
    botw::abi::call<void>(base_fn, this);

    botw::GuestLocal<MtxBuf> mtx_buf;
    uking::action::detail::vcallAt<void>(this, 0x10, 0x7c, mtx_buf.ptr());

    void* rigid = uking::action::detail::readPtr(this, 0x2c);
    if (rigid != nullptr) {
        const u32 expected_id = uking::action::detail::readField<u32>(this, 0x30);
        if (uking::action::detail::readField<u32>(rigid, 0x0c) == expected_id) {
            botw::abi::call<void>(0x03c6fe5cu, mtx_buf.ptr(),
                                  uking::action::detail::fieldPtr(rigid, 0x7c));
            const f32 zero_f = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x1017cb98u>());
            uking::action::detail::writeField<u32>(
                rigid, 0x138, uking::action::detail::readField<u32>(rigid, 0x138) | 8u);
            uking::action::detail::writeField<f32>(rigid, 0x70, zero_f);
            uking::action::detail::writeField<f32>(rigid, 0x74, zero_f);
            uking::action::detail::writeField<f32>(rigid, 0x78, zero_f);
        }
    }

    const auto* default_name = botw::abi::call<const sead::SafeString*>(0x033a430cu);
    default_name->callAssureTermination();
    mTgtName.callAssureTermination();
    void* node =
        botw::abi::call<void*>(0x037a7f44u, rawPtr(mActor), default_name->cstr(), mTgtName.cstr());
    if (node != nullptr) {
        if (botw::abi::call<s32>(0x03485c18u, node) != 0) {
            const f32 blend = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x1017cb9cu>());
            botw::abi::call<void>(0x03489a80u, node, mtx_buf.ptr(), blend);
            return;
        }
        botw::abi::call<void>(0x03486cd4u, node, mtx_buf.ptr(), 1);
    }
}

void GuardFrontBarrier::enter() { updateBarrier(0x029e4830u); }

void GuardFrontBarrier::calc() { updateBarrier(0x029e4834u); }

void GuardFrontBarrier::leave() {
    botw::abi::call<void>(0x029e48e8u, this);
    const auto* default_name = botw::abi::call<const sead::SafeString*>(0x033a430cu);
    default_name->callAssureTermination();
    mTgtName.callAssureTermination();
    void* node =
        botw::abi::call<void*>(0x037a7f44u, rawPtr(mActor), default_name->cstr(), mTgtName.cstr());
    if (node != nullptr && botw::abi::call<s32>(0x03485c18u, node) != 0) {
        const f32 blend = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x1017cb9cu>());
        auto* zero_vec = botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>();
        botw::abi::call<void>(0x03489708u, node, zero_vec, blend);
        botw::abi::call<void>(0x03489868u, node, zero_vec, blend);
    }
}

void GuardFrontBarrier::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029e48ecu, this);
    getStaticParam(&mTgtName, "TgtName");
#endif
}

BOTW_EXPORT(0x029c03e4, &GuardFrontBarrier::destroy);
BOTW_EXPORT(0x029c043c, &GuardFrontBarrier::enter);
BOTW_EXPORT(0x029c0580, &GuardFrontBarrier::calc);
BOTW_EXPORT(0x029c06c4, &GuardFrontBarrier::leave);
BOTW_EXPORT(0x029c07a0, &GuardFrontBarrier::loadParams);

} // namespace uking::behavior
