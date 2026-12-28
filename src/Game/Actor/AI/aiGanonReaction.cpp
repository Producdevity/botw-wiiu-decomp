#include "Game/Actor/AI/aiGanonReaction.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GanonReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    using GanonActorType = sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x100fe7c4u>;

    if (botw::abi::call<u32>(0x025a1ff0u, this) != 0u) {
        void* ganon = dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u);
        if (ganon != nullptr) {
            botw::abi::call<void>(0x024762c0u, ganon, 0u);
            botw::abi::call<void>(0x02476628u, ganon);
            botw::abi::call<void>(0x02477130u, ganon);
            botw::abi::call<void>(0x02475c98u, ganon);
            botw::abi::call<void>(0x02c1a5fcu, rawPtr(mActor));
        }
        botw::abi::call<void>(0x025a1ce8u, this, params);
        return;
    }

    void* ganon = dynamicCast<GanonActorType>(rawPtr(mActor), 0xe8u);
    if (ganon == nullptr) {
        setFailed();
        return;
    }

    void* actor = rawPtr(mActor);
    const u32 field_fc = static_cast<u32>(fieldAt<be<u32>>(actor, 0xfcu));
    void* field_4fc = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu));
    const bool has_flag_4fc =
        field_4fc != nullptr &&
        ((static_cast<u32>(fieldAt<be<u32>>(field_4fc, 0x0u)) >> 17) & 1u) != 0u;
    if ((field_fc != 0u || has_flag_4fc || botw::abi::call<u32>(0x02644a18u, this, ganon) != 0u) &&
        ((static_cast<u16>(fieldAt<be<u16>>(ganon, 0xec8u)) >> 4) & 1u) == 0u &&
        ((static_cast<u32>(fieldAt<be<u32>>(ganon, 0xea4u)) >> 10) & 1u) == 0u &&
        static_cast<u32>(fieldAt<be<u32>>(ganon, 0xea0u)) == 0u) {
        fieldAt<be<u32>>(ganon, 0xea4u) =
            static_cast<u32>(fieldAt<be<u32>>(ganon, 0xea4u)) | 0x4000u;
        botw::abi::call<void>(0x02af4174u, ganon, 1u);
        botw::abi::call<void>(kAiChangeChildByName, this, botw::global_ptr_at<u8, 0x100fe7f8u>(),
                              nullptr);
        return;
    }

    void* hit_info = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
    if (hit_info != nullptr) {
        const u32 hit_type = virtualCall<u32>(hit_info, 0x1cu, 7u);
        if ((hit_type >= 9u && hit_type <= 12u) || hit_type == 14u || hit_type == 21u ||
            hit_type == 22u) {
            botw::abi::call<void>(0x025a1fccu, this);
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x100fe7e8u>(), nullptr);
            return;
        }
    }

    botw::GuestLocal<sead::SafeString> key_1(sead::SafeString::fromGuestAddr(0x100fe814u));
    void* link_ptr = botw::abi::call<void*>(0x031271f0u, &fieldAt<u8>(ganon, 0xbf0u), key_1.ptr());
    if (botw::abi::call<u32>(0x0378db34u, link_ptr) != 0u) {
        botw::GuestLocal<sead::SafeString> key_2(sead::SafeString::fromGuestAddr(0x100fe814u));
        void* link_ptr_2 =
            botw::abi::call<void*>(0x031271f0u, &fieldAt<u8>(ganon, 0xbf0u), key_2.ptr());
        void* proc = botw::abi::call<void*>(0x0378de50u, link_ptr_2, 0u, 0u);
        using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100fe784u>;
        void* target_actor = dynamicCast<ActorType>(proc, 0xe8u);
        if (target_actor != nullptr) {
            const s32 count = botw::abi::call<s32>(0x02c1998cu, target_actor);
            for (s32 i = 0; i < count; ++i) {
                void* entry = botw::abi::call<void*>(0x02c19904u, target_actor, i);
                if (entry != nullptr &&
                    ((static_cast<u32>(fieldAt<be<u32>>(entry, 0x18u)) >> 1) & 1u) != 0u) {
                    botw::abi::call<void>(kAiChangeChildByName, this,
                                          botw::global_ptr_at<u8, 0x100fe820u>(), nullptr);
                    return;
                }
            }
        }
    }

    botw::abi::call<void>(0x025a1ce8u, this, params);
}

bool GanonReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c160u, 0x1048c164u, 0x100fe7d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100fe774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe754u>>(type);
}

void GanonReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x026449bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02644a78, &GanonReaction::enter_);
BOTW_EXPORT(0x02645234, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02645270, &aiPostLeave);
BOTW_EXPORT(0x0264527c, &GanonReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02644f80, &GanonReaction::loadParams_);

} // namespace uking::ai
