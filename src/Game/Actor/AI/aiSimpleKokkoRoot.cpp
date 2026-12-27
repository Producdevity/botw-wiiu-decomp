// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleKokkoRoot.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using KokkoTargetActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10487c48u, 0x10487c4cu, 0x101539a8u>;

struct KokkoInlineParamStorage {
    u8 entries[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(KokkoInlineParamStorage, 0x684);

} // namespace

bool SimpleKokkoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da78u, 0x1048da7cu, 0x10153958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153938u>>(type);
}

void SimpleKokkoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = rawPtr(mActor);
    void* sub388 = rawPtr(fieldAt<gptr<void>>(actor, 0x388u));
    if (sub388 == nullptr)
        return;

    void* mgr = virtualCall<void*>(sub388, 0x4u, 7u);
    virtualCall<void>(mgr, 0x0u, 9u, 5u, 1u);

    if (void* phys = botw::abi::call<void*>(0x037966a8u, actor)) {
        botw::GuestLocal<sead::Vector3f> front;
        const void* cur_actor = rawPtr(mActor);
        fieldAt<be<u32>>(front.ptr(), 0x0u) = fieldAt<be<u32>>(cur_actor, 0x200u);
        fieldAt<be<u32>>(front.ptr(), 0x4u) = fieldAt<be<u32>>(cur_actor, 0x210u);
        fieldAt<be<u32>>(front.ptr(), 0x8u) = fieldAt<be<u32>>(cur_actor, 0x220u);
        botw::abi::call<void>(0x0344a29cu, phys, front.ptr());
        botw::abi::call<void>(0x0344bac4u, phys);
        botw::GuestLocal<be<u32>> flag(8u);
        botw::abi::call<void>(0x0344baccu, phys, flag.ptr());
    }

    void* body_key = botw::abi::call<void*>(0x02c1960cu);
    void* body_list = botw::abi::call<void*>(
        0x034bcbbcu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u)), body_key);
    const f32 atk_f = botw::global_at<be<f32>, 0x101539c8u>();
    if (body_list != nullptr) {
        void* body = nullptr;
        if (fieldAt<be<s32>>(body_list, 0xcu) != 0) {
            auto* items = rawPtr(fieldAt<gptr<gptr<void>>>(body_list, 0x14u));
            body = rawPtr(*items);
        }
        if (body != nullptr) {
            void* atk_mgr = botw::abi::call<void*>(0x02c199c0u, rawPtr(mActor));
            void* sub39c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x39cu));
            void* holder78 = rawPtr(fieldAt<gptr<void>>(sub39c, 0x78u));
            auto* entries = rawPtr(fieldAt<gptr<gptr<void>>>(holder78, 0x244u));
            if (static_cast<u32>(fieldAt<be<u32>>(holder78, 0x240u)) > 8u)
                entries += 8;
            const u32 val2c = fieldAt<be<u32>>(rawPtr(*entries), 0x2cu);
            botw::abi::call<void>(0x02c14f90u, atk_mgr, 0x2000u, 9u, val2c, 0u, 0u, 1u, -1, atk_f,
                                  0u, 1u, -1);
            auto* actor_bytes = static_cast<u8*>(static_cast<void*>(rawPtr(mActor)));
            botw::abi::call<void>(0x03486cd4u, body, actor_bytes + 0x1f8u, 1u);
            botw::abi::call<void>(0x02c19d74u, body, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x02c199ecu, body, 0u);
        }
    }

    std::memcpy(&fieldAt<be<u32>>(this, 0x38u), rawPtr(mAliveTime_s), sizeof(u32));
    fieldAt<be<u32>>(this, 0x40u) = botw::global_at<be<u32>, 0x101539ccu>();
    std::memcpy(&fieldAt<be<u32>>(this, 0x3cu), rawPtr(mAliveTime_s), sizeof(u32));
    fieldAt<be<u32>>(this, 0x44u) = botw::global_at<be<u32>, 0x101539c8u>();

    void* target = rawPtr(*static_cast<const gptr<void>*>(rawPtr(mAttackTargetActorLink_a)));
    void* casted_target = dynamicCast<KokkoTargetActorTypeNode>(target, 0u);

    botw::GuestLocal<KokkoInlineParamStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x028a46d4u);
    pack->count = 0;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101539d0u));
    const void* link_arg = casted_target != nullptr
                               ? static_cast<const void*>(&fieldAt<u8>(this, 0x2cu))
                               : static_cast<const void*>(botw::global_ptr_at<u8, 0x1057f3c4u>());
    botw::abi::call<void>(0x030ec8d0u, pack.ptr(), link_arg, key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x101539dcu>(""),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028a4770u, 0u, 0u);
}

void SimpleKokkoRoot::leave_() {}

void SimpleKokkoRoot::loadParams_() {
    getStaticParam(&mAliveTime_s, "AliveTime");
    getAITreeVariable(&mAttackTargetActorLink_a, "AttackTargetActorLink");
}

BOTW_EXPORT(0x028a4184, &SimpleKokkoRoot::enter_);
BOTW_EXPORT(0x028a4a00, &SimpleKokkoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a4608, &SimpleKokkoRoot::leave_);
BOTW_EXPORT(0x028a460c, &SimpleKokkoRoot::loadParams_);

} // namespace uking::ai
