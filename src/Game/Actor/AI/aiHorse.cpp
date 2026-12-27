// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorse.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

struct HorseInlineParamPack {
    u8 mParams[0x20 * 0x34]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(HorseInlineParamPack, 0x684);

void changeChildWithNegOneInt(Horse* self) {
    botw::GuestLocal<HorseInlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x026b2abcu);
    pack->mCount = 0;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1010f228u>(""));
    reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr())->addInt(-1, *key, -1);
    aiChangeChildRaw(self, rodataStr<0x1010f1f8u>(""),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x026b2b58u, 0u, 0u);
}

void setGdtRiderState(s32 state) {
    botw::GuestLocal<sead::SafeString> gdt_key(rodataStr<0x1010f23cu>(""));
    botw::abi::call<u32>(0x0320400cu, rawPtr(botw::global_at<gptr<u8>, 0x1046d5b0u>()), state,
                         gdt_key.ptr());
}

} // namespace

bool Horse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5a4u, 0x1048c5a8u, 0x1010efe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010ef68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010ef58u>>(type);
}

void Horse::leave_() { botw::abi::tail_call<void>(0x026b0284u, this); }

void Horse::loadParams_() {
    getStaticParam(&mDistanceFall_s, "DistanceFall");
    getStaticParam(&mDistanceFallDie_s, "DistanceFallDie");
}

bool Horse::handleMessage_(const ksys::Message& message) {
    void* actor = rawPtr(mActor);
    auto* rtti_init = botw::global_ptr_at<be<u32>, 0x10487250u>();
    auto* rtti_ptr = botw::global_ptr_at<be<u32>, 0x1048724cu>();
    if (static_cast<u32>(*rtti_init) == 0u) {
        *rtti_init = 1u;
        *rtti_ptr = 0x1010f010u;
    }
    if (actor == nullptr || virtualCall<u32>(actor, 0xe8u, 0u, rtti_ptr) == 0u)
        actor = nullptr;

    void* sub_ctrl = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);
    const u32 msg_type = msgType(message);

    if (msg_type == 0x03000007u) {
        if (actor != nullptr && sub_ctrl != nullptr &&
            (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) != 0u) {
#if BOTW_GUEST_LAYOUT
            auto* flag_word = botw::guest_to_host<u32>(botw::host_to_guest(sub_ctrl) + 0x108u);
            constexpr u32 kBeBit0 =
                std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
            __atomic_fetch_or(flag_word, kBeBit0, __ATOMIC_SEQ_CST);
#else
            fieldAt<be<u32>>(sub_ctrl, 0x108u) =
                static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x108u)) | 1u;
#endif
            return true;
        }
        aiChangeChildRaw(this, rodataStr<0x1010f204u>(""), nullptr);
        return true;
    }

    if (msg_type == 0x03800001u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1010f214u>(""))) {
            changeChildWithNegOneInt(this);
            return false;
        }
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f1f8u>(""))) {
            setGdtRiderState(1);
            return true;
        }
        return false;
    }

    if (msg_type < 0x0380001du || msg_type > 0x0380001eu)
        return false;

    bool has_ride_child = true;
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f1f0u>(""))) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f214u>("")))
            has_ride_child = false;
    }
    const bool is_riding_child = aiIsCurrentChildRaw(this, rodataStr<0x1010f1f8u>(""));

    if ((fieldAt<u8>(this, 0x28u) & 0x30u) != 0u)
        return true;

    if (has_ride_child || is_riding_child) {
        if (sub_ctrl == nullptr ||
            (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) == 0u) {
            void* data = msgData(message);
            if (data == nullptr)
                return true;
            if (has_ride_child)
                changeChildWithNegOneInt(this);
            if (msg_type == 0x0380001eu)
                botw::abi::call<void>(0x026b1fc0u, this);
            else
                botw::abi::call<void>(0x026b20c8u, this, data);
            return true;
        }
    }

    if (sub_ctrl != nullptr &&
        (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) == 1u) {
        return true;
    }

    setGdtRiderState(2);
    return true;
}

BOTW_EXPORT(0x026b2cd8, &Horse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b2d94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b1fbc, &Horse::leave_);
BOTW_EXPORT(0x026b21b4, &Horse::handleMessage_);
BOTW_EXPORT(0x026b2640, &Horse::loadParams_);

} // namespace uking::ai
