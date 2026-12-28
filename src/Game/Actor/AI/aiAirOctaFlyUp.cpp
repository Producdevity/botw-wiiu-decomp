// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaFlyUp.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100c8030u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

u32 readCoreTableIdx(u32 core_id) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + core_id * 4u));
#else
    (void)core_id;
    return 0u;
#endif
}

void sendFlyUpStateMessage(AirOctaFlyUp* self, void* actor, u32 state_value) {
    botw::GuestLocal<ActorAcquireHandle> handle{};
    void* data = botw::abi::call<void*>(0x024c4b34u, self);
    if (static_cast<s32>(fieldAt<be<s32>>(data, 0x8u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), static_cast<void*>(nullptr));
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return;
    }

    const u32 holder = static_cast<u32>(fieldAt<be<u32>>(data, 0x4u));
    const u32 actor_id = static_cast<u32>(fieldAt<be<u32>>(data, 0x8u));
    const u8 flag = fieldAt<u8>(data, 0xcu);
    void* lock_obj = botw::abi::call<void*>(0x0378d87cu, holder);
    void* target = botw::abi::call<void*>(0x0378d8dcu, holder, actor_id, flag);
    u32 acc_ok = 0u;
    if (target != nullptr) {
        const auto* type = ActorTypeNode::get();
        if (virtualCall<u32>(target, 0xe8u, 0u, type) == 0u)
            target = nullptr;
        acc_ok = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), target);
    }
    if (lock_obj != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock_obj);
    if (acc_ok != 0u) {
        fieldAt<be<u32>>(self, 0x34u) = state_value;
        botw::GuestLocal<be<u32>> msg_type(0x080000c8u);
        const u32 msg_dst = botw::abi::call<u32>(0x030e0414u, handle.ptr());
        botw::abi::call<void>(0x03799f3cu, actor, msg_dst, msg_type.ptr(),
                              reinterpret_cast<u8*>(self) + 0x34u, 0u);
    }
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

} // namespace

bool AirOctaFlyUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1ccu, 0x1048b1d0u, 0x100c8020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8000u>>(type);
}

bool AirOctaFlyUp::init_(sead::Heap* heap) { return true; }

void AirOctaFlyUp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* data = botw::abi::call<void*>(0x024c4b34u, this)) {
        fieldAt<be<f32>>(data, 0xD8u) = 0.0f;
        botw::abi::call<void>(0x024c4674u, data);
    }
    fieldAt<be<f32>>(this, 0x2Cu) = fieldAt<be<f32>>(rawPtr(mActor), 0x214u);
    aiChangeChildRaw(this, rodataStr<0x100c8054u>("開始"));
}

void AirOctaFlyUp::calc_() {
    void* data = botw::abi::call<void*>(0x024c4b34u, this);
    if (data == nullptr)
        return;

    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 idx = readCoreTableIdx(core_id);
    const u32 dt_slot_off = idx < 3u ? (0xd8u + idx * 4u) : 0xd8u;
    const f32 dt = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(mgr, dt_slot_off)), 0x0u);

    const f32 elapsed = static_cast<f32>(fieldAt<be<f32>>(this, 0x30u)) + dt;
    fieldAt<be<f32>>(this, 0x30u) = elapsed;

    f32 ratio = elapsed / static_cast<f32>(*mFlyUpDuration_s);
    const f32 one = botw::global_at<be<f32>, 0x100c805cu>();
    if (ratio > one)
        ratio = one;

    const f32 two_ratio = ratio + ratio;
    const f32 base_val = botw::global_at<be<f32>, 0x100c8060u>();
    const f32 delta = two_ratio - one;
    f32 shaped{};
    if (two_ratio < one) {
        const f32 p = botw::abi::call<f32>(0x0421067cu, base_val,
                                           botw::global_at<be<f32>, 0x100c8064u>() * delta);
        shaped = botw::global_at<be<f32>, 0x100c806cu>() * p;
    } else {
        const f32 p = botw::abi::call<f32>(0x0421067cu, base_val,
                                           botw::global_at<be<f32>, 0x100c8068u>() * delta);
        shaped = botw::global_at<be<f32>, 0x100c806cu>() * (base_val - p);
    }
    fieldAt<be<f32>>(data, 0xd8u) = static_cast<f32>(*mTargetDistance_d) * shaped;
    botw::abi::call<void>(0x024c4674u, data);

    const f32 actor_y = fieldAt<be<f32>>(rawPtr(mActor), 0x214u);
    botw::GuestLocal<sead::SafeString> key_start(rodataStr<0x100c807cu>("開始"));
    const u32 is_start = botw::abi::call<u32>(kAiIsCurrentChild, this, key_start.ptr());
    const f32 c8070 = botw::global_at<be<f32>, 0x100c8070u>();

    if (is_start != 1u) {
        const f32 c8074 = botw::global_at<be<f32>, 0x100c8074u>();
        if (!((actor_y - static_cast<f32>(fieldAt<be<f32>>(this, 0x2cu))) <
              (static_cast<f32>(*mTargetDistance_d) * c8074)) ||
            !(elapsed < (static_cast<f32>(*mFlyUpDuration_s) * c8070))) {
            sendFlyUpStateMessage(this, rawPtr(mActor), 2u);
        }
        return;
    }

    if (fieldAt<u8>(this, 0x38u) == 0u) {
        auto* child = vcallGetCurrentChild();
        if (virtualCall<u32>(child, 0x0cu, 4u) == 0u && virtualCall<u32>(child, 0x0cu, 3u) == 0u)
            return;

        if (void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u))) {
            botw::GuestLocal<sead::SafeString> key_as(rodataStr<0x100c8084u>("FlyUp"));
            const f32 blend = botw::global_at<be<f32>, 0x100c8078u>();
            botw::abi::call<void>(0x0370dcf8u, as_ctrl, key_as.ptr(), 0u, 0u, 1u, blend, blend);
        }
        fieldAt<u8>(this, 0x38u) = 1u;
    }

    bool should_finish = false;
    if (!(shaped < one)) {
        void* data2 = botw::abi::call<void*>(0x024c4b34u, this);
        should_finish = !(actor_y < static_cast<f32>(fieldAt<be<f32>>(data2, 0xc0u)));
    }
    if (!should_finish) {
        should_finish = !(elapsed < (static_cast<f32>(*mFlyUpDuration_s) * c8070));
    }
    if (should_finish)
        sendFlyUpStateMessage(this, rawPtr(mActor), 3u);
}

void AirOctaFlyUp::leave_() {
    if (void* data = botw::abi::call<void*>(0x024c4b34u, this)) {
        const f32 next_height = fieldAt<be<f32>>(data, 0xDCu) + *mTargetDistance_d;
        fieldAt<be<f32>>(data, 0xD8u) = 0.0f;
        fieldAt<be<f32>>(data, 0xDCu) = next_height;
        botw::abi::call<void>(0x024c4674u, data);
    }
}

void AirOctaFlyUp::loadParams_() {
    getStaticParam(&mFlyUpDuration_s, "FlyUpDuration");
    getDynamicParam(&mTargetDistance_d, "TargetDistance");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c56ec, &AirOctaFlyUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c4ad8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c4b2c, &AirOctaFlyUp::init_);
BOTW_EXPORT(0x024c4bb8, &AirOctaFlyUp::enter_);
BOTW_EXPORT(0x024c4c1c, &AirOctaFlyUp::calc_);
BOTW_EXPORT(0x024c5140, &AirOctaFlyUp::leave_);
BOTW_EXPORT(0x024c5198, &AirOctaFlyUp::loadParams_);
} // namespace uking::ai
