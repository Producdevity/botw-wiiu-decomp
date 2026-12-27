// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBowlPin.h"

#include <array>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

bool isBowlPinChild(const BowlPin* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

void changeBowlPinChild(BowlPin* self, u32 str_addr) {
    botw::abi::call<void>(kAiChangeChildByName, self, uking::action::detail::globalPtr(str_addr),
                          nullptr);
}

} // namespace

bool BowlPin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6c8u, 0x1048b6c4u, 0x100d6840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6820u>>(type);
}

bool BowlPin::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void BowlPin::calc_() {
    namespace ad = uking::action::detail;
    void* const actor = ad::ptrOf(mActor);
    const f32 up_x = ad::readField<f32>(actor, 0x1fc);
    const f32 up_y_raw = ad::readField<f32>(actor, 0x20c);
    const f32 up_z = ad::readField<f32>(actor, 0x21c);

    const f32 sq_len = std::fmaf(up_z, up_z, std::fmaf(up_x, up_x, up_y_raw * up_y_raw));
    const f32 zero_f = ad::readGlobal<f32>(0x100d6868u);
    f32 up_y = up_y_raw;
    if (sq_len > zero_f) {
        const f32 half_c = ad::readGlobal<f32>(0x100d686cu);
        const f32 three_c = ad::readGlobal<f32>(0x100d6870u);
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq_len)));
        const f32 inv_len = -std::fmaf(est * est, sq_len, -three_c) * (est * half_c);
        up_y = up_y_raw * inv_len;
    }

    const f32 deg = ad::readField<f32>(ad::ptrOf(mDegree_s), 0);
    const f32 angle_rad = deg * ad::readGlobal<f32>(0x100d6874u);
    const f64 sin_thresh = botw::abi::call<f64>(0x04210514u, static_cast<f64>(angle_rad));
    const bool is_tipped = static_cast<f64>(up_y) < sin_thresh;

    auto* const child = vcallGetCurrentChild();

    if ((isBowlPinChild(this, 0x100d6890u) || isBowlPinChild(this, 0x100d68a0u)) &&
        aiIsChildChangeable(child)) {
        changeBowlPinChild(this, 0x100d68b0u);
    } else if (isBowlPinChild(this, 0x100d68b0u) && aiIsChildChangeable(child) && is_tipped) {
        changeBowlPinChild(this, 0x100d6880u);
    } else if (isBowlPinChild(this, 0x100d68c0u) && aiIsChildChangeable(child) && !is_tipped) {
        changeBowlPinChild(this, 0x100d6888u);
    } else if (isBowlPinChild(this, 0x100d6888u) && aiIsChildFinished(child)) {
        changeBowlPinChild(this, 0x100d68b0u);
    } else if (isBowlPinChild(this, 0x100d6880u) && aiIsChildFinished(child)) {
        changeBowlPinChild(this, 0x100d68c0u);
    }

    if (((mStateFlags & 2u) != 0u && (mStateFlags & 1u) != 0u) ||
        botw::abi::call<u32>(0x02c1b38cu, actor, 0u) == 0u) {
        return;
    }

    void* const hit_info = botw::abi::call<void*>(0x02c1b350u, actor, 0u);
    botw::GuestLocal<std::array<u8, 12>> handle{};
    const s32 link_idx = ad::readField<s32>(hit_info, 0x38);
    if (link_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* const link_mgr = ad::readPtr(hit_info, 0x34);
        void* const lock = botw::abi::call<void*>(0x0378d87cu, link_mgr);
        const u8 link_flag = ad::readField<u8>(hit_info, 0x3c);
        void* const target = botw::abi::call<void*>(0x0378d8dcu, link_mgr, link_idx, link_flag);
        if (target != nullptr) {
            using ActorType =
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100d6850u>;
            void* const cast_target = dynamicCast<ActorType>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast_target);
        }
        if (lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }

    botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x100d6878u));
    auto* const name_a = botw::abi::call<sead::SafeString*>(0x030e0578u, handle.ptr());
    if (name_a->isEqual(*key_a) && (mStateFlags & 2u) == 0u && aiIsChildChangeable(child)) {
        mStateFlags = static_cast<u8>(mStateFlags | 2u);
        changeBowlPinChild(this, 0x100d6890u);
    } else {
        botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x100d68d0u));
        auto* const name_b = botw::abi::call<sead::SafeString*>(0x030e0578u, handle.ptr());
        if (name_b->isEqual(*key_b) && (mStateFlags & 1u) == 0u && aiIsChildChangeable(child)) {
            mStateFlags = static_cast<u8>(mStateFlags | 1u);
            changeBowlPinChild(this, 0x100d68a0u);
        }
    }

    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void BowlPin::leave_() {}

void BowlPin::loadParams_() { getStaticParam(&mDegree_s, "Degree"); }

BOTW_EXPORT(0x0252637c, &BowlPin::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02525bb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02525c04, &BowlPin::init_);
BOTW_EXPORT(0x02525c1c, &BowlPin::calc_);
BOTW_EXPORT(0x02526250, &BowlPin::leave_);
BOTW_EXPORT(0x02526254, &BowlPin::loadParams_);

} // namespace uking::ai
