// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonFlameBall.h"

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100fdb10u>;
using GanonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x100fdb50u>;

void copyVec3Bits(void* dst, u32 dst_off, const void* src, u32 src_off) {
    fieldAt<be<u32>>(dst, dst_off) = static_cast<u32>(fieldAt<be<u32>>(src, src_off));
    fieldAt<be<u32>>(dst, dst_off + 4u) = static_cast<u32>(fieldAt<be<u32>>(src, src_off + 4u));
    fieldAt<be<u32>>(dst, dst_off + 8u) = static_cast<u32>(fieldAt<be<u32>>(src, src_off + 8u));
}

void copyActorPosBits(void* dst, u32 dst_off, const void* actor) {
    fieldAt<be<u32>>(dst, dst_off) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
    fieldAt<be<u32>>(dst, dst_off + 4u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
    fieldAt<be<u32>>(dst, dst_off + 8u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
}

void initParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x02641954u);
    fieldAt<be<s32>>(pack, 0x680u) = 0;
}

void finalizeParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x026419f0u, 0u, 0u);
}

} // namespace

void GanonFlameBall::loadParams_() {
    getStaticParam(&mExplosionTime_s, "ExplosionTime");
    getStaticParam(&mChaseAngleLimit_s, "ChaseAngleLimit");
    getStaticParam(&mReflectSpeedRate_s, "ReflectSpeedRate");
    getStaticParam(&mIsForceDelete_s, "IsForceDelete");
    getStaticParam(&mIsAdjustHeight_s, "IsAdjustHeight");
    getStaticParam(&mIsSetParentSystemGroupHandler_s, "IsSetParentSystemGroupHandler");
    getStaticParam(&mIsSetBindSpeed_s, "IsSetBindSpeed");
    getStaticParam(&mIsIgnoreObject_s, "IsIgnoreObject");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mRange_m, "Range");
    getMapUnitParam(&mAtkRadiusMax_m, "AtkRadiusMax");
}

bool GanonFlameBall::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void GanonFlameBall::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<be<u32>>(this, 0x88u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fdb60u>());
    void* actor = rawPtr(mActor);
    if (void* obj = virtualCall<void*>(actor, 0xe8u, 96u)) {
        botw::abi::call<void>(0x031983c8u, obj, 0u);
        botw::abi::call<void>(0x031982f0u, obj, 1u);
    }

    actor = rawPtr(mActor);
    if (void* sub_f4 = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u))) {
        for (u32 v = 3u; v <= 5u; ++v) {
            botw::GuestLocal<be<u32>> val(v);
            botw::abi::call<void>(0x034878b0u, sub_f4, val.ptr());
        }
        actor = rawPtr(mActor);
    }

    copyVec3Bits(this, 0x68u, actor, 0x25cu);
    const f32 len = botw::abi::call<f32>(0x03c6fcf0u, reinterpret_cast<u8*>(this) + 0x68u);
    fieldAt<be<f32>>(this, 0x90u) = len;
    fieldAt<be<f32>>(this, 0x8cu) = len;
    fieldAt<be<f32>>(this, 0xbcu) = len;

    copyVec3Bits(this, 0x74u, botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(), 0x0u);
    actor = rawPtr(mActor);
    copyActorPosBits(this, 0x5cu, actor);
    fieldAt<u8>(this, 0x83u) = 1u;
    fieldAt<u8>(this, 0x81u) = 0u;
    fieldAt<u8>(this, 0x80u) = 0u;
    fieldAt<u8>(this, 0x85u) = 0u;

    const s32 status =
        static_cast<s32>(fieldAt<be<s32>>(rawPtr(fieldAt<gptr<void>>(actor, 0x390u)), 0xacu));
    if (status == 2) {
        aiChangeChildRaw(this, rodataStr<0x100fdb8cu>(""), nullptr);
        if (void* obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u)) {
            botw::abi::call<void>(0x031983c8u, obj, 1u);
            botw::abi::call<void>(0x03197e04u, obj, 0u);
            const u32 flags19c =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(obj, 0x14u)), 0x19cu));
            const u8 flags86 = fieldAt<u8>(obj, 0x86u);
            if ((flags19c & 1u) != 0u && (flags86 & 1u) == 0u)
                botw::abi::call<void>(0x031979fcu, obj, 0, 2, 0, 1, 0);
        }
        botw::abi::call<void>(0x0263e444u, this);
        botw::abi::call<void>(0x0263e44cu, this, 1u);
        fieldAt<u8>(this, 0x82u) = 1u;
        fieldAt<u8>(this, 0x84u) = 1u;
        actor = rawPtr(mActor);
        fieldAt<be<u32>>(this, 0x104u) =
            static_cast<u32>(*reinterpret_cast<const be<u32>*>(rawPtr(mExplosionTime_s)));
    } else if (status == 3) {
        void* target =
            dynamicCast<BaseActorTypeNode>(botw::abi::call<void*>(0x0378af6cu, actor), 0xe8u);
        if (target != nullptr) {
            copyActorPosBits(this, 0x5cu, target);
            fieldAt<be<f32>>(this, 0x60u) =
                static_cast<f32>(fieldAt<be<f32>>(target, 0x214u)) +
                static_cast<f32>(botw::global_at<be<f32>, 0x100fda70u>());
            botw::abi::call<void>(0x0263e624u, this, 1u);
        }

        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initParamPack(pack.ptr());

        const auto* str_obj = virtualCall<const sead::SafeString*>(this, 0xcu, 34u);
        str_obj->callAssureTermination();
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fdbd4u>(""));
            pack->addPointer(const_cast<char*>(str_obj->cstr()), *key,
                             ksys::act::ai::AIDefParamType::String, -1);
        }
        {
            botw::GuestLocal<sead::Vector3f> v;
            virtualCallThis<void>(this, 0xcu, 36u, v.ptr(), this);
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fdbb4u>(""));
            pack->addVec3(*v, *key, -1);
        }
        {
            botw::GuestLocal<sead::Vector3f> v;
            virtualCallThis<void>(this, 0xcu, 35u, v.ptr(), this);
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fdb9cu>(""));
            pack->addVec3(*v, *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fdbc0u>(""));
            pack->addBool(false, *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fdba8u>(""));
            pack->acquireActor(static_cast<ksys::act::BaseProc*>(target), *key, -1);
        }
        aiChangeChildRaw(this, rodataStr<0x100fdb94u>(""), pack.ptr());

        actor = rawPtr(mActor);
        if (void* sub_f4 = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u))) {
            botw::abi::call<void>(0x03489708u, sub_f4,
                                  botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(),
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100fdb80u>()));
            botw::abi::call<void>(0x0348cfa4u, sub_f4,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100fdb64u>()));
            if (target != nullptr && static_cast<bool>(*rawPtr(mIsSetParentSystemGroupHandler_s))) {
                botw::abi::call<void>(0x034874dcu, sub_f4,
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(target, 0x3a0u)), 0xd8u)));
            }
            actor = rawPtr(mActor);
        }
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & ~0x00000020u;
        fieldAt<u8>(this, 0x82u) = 0u;
        fieldAt<u8>(this, 0x84u) = 1u;
        finalizeParamPack(pack.ptr());
        actor = rawPtr(mActor);
        fieldAt<be<u32>>(this, 0x104u) =
            static_cast<u32>(*reinterpret_cast<const be<u32>*>(rawPtr(mExplosionTime_s)));
    } else {
        if (void* sub_f4 = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u))) {
            if (botw::abi::call<u32>(0x03485c18u, sub_f4) != 0u)
                botw::abi::call<void>(0x03485f68u, sub_f4);
        }
        aiChangeChildRaw(this, rodataStr<0x100fdbe0u>(""), nullptr);
        fieldAt<u8>(this, 0x84u) = 0u;
        fieldAt<u8>(this, 0x82u) = 0u;
        actor = rawPtr(mActor);
        fieldAt<be<u32>>(this, 0x104u) =
            static_cast<u32>(*reinterpret_cast<const be<u32>*>(rawPtr(mExplosionTime_s)));
    }

    botw::GuestLocal<sead::SafeString> target_name(rodataStr<0x100fdbf0u>(""));
    const auto* actor_name =
        reinterpret_cast<const sead::SafeString*>(static_cast<const u8*>(actor) + 4u);
    if (actor_name->isEqual(*target_name)) {
        fieldAt<be<u32>>(this, 0x108u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fdb84u>());
    } else {
        fieldAt<be<u32>>(this, 0x108u) = static_cast<u32>(botw::global_at<be<u32>, 0x100fdb88u>());
    }
}

void GanonFlameBall::leave_() {}

bool GanonFlameBall::handleMessage_(const ksys::Message* message) {
    if (message == nullptr || virtualCall<s32>(message, 0u, 5u) != -1)
        return false;

    if (msgType(*message) == 0x0800003au) {
        if (msgData(*message) == nullptr)
            return false;
        const void* data = msgData(*message);
        copyVec3Bits(this, 0x98u, data, 0x0u);
        botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0xb0u,
                              static_cast<const u8*>(data) + 0x18u);
        fieldAt<u8>(this, 0x82u) = 1u;
        fieldAt<be<u32>>(this, 0xbcu) = static_cast<u32>(fieldAt<be<u32>>(data, 0x24u));
        return true;
    }
    if (msgType(*message) == 0x0800004du) {
        const auto* data = static_cast<const gptr<void>*>(msgData(*message));
        if (void* actor_ptr = rawPtr(data[0])) {
            botw::abi::call<void>(0x0378dce8u, reinterpret_cast<u8*>(this) + 0xecu, actor_ptr, 0u);
            if (void* ganon = dynamicCast<GanonActorTypeNode>(rawPtr(data[0]), 0xe8u)) {
                bool valid_offset = true;
#if BOTW_GUEST_LAYOUT
                valid_offset = (botw::host_to_guest(ganon) + 0xf04u) != 0u;
#endif
                if (valid_offset) {
                    const u32 shift = static_cast<u32>(fieldAt<be<u32>>(data, 0x14u)) & 0x3fu;
                    const u32 mask = (shift < 32u) ? (1u << shift) : 0u;
                    fieldAt<be<u32>>(ganon, 0xf8cu) =
                        static_cast<u32>(fieldAt<be<u32>>(ganon, 0xf8cu)) & ~mask;
                }
            }
        }
        fieldAt<u8>(this, 0x84u) = 1u;
        return true;
    }
    if (msgType(*message) == 0x08000004u) {
        fieldAt<u8>(this, 0x85u) = 1u;
        return true;
    }
    return false;
}

bool GanonFlameBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x100fda98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fda88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fda78u>>(type);
}

BOTW_EXPORT(0x02640d0c, &GanonFlameBall::loadParams_);

BOTW_EXPORT(0x0263e43c, &GanonFlameBall::init_);
BOTW_EXPORT(0x0263e6fc, &GanonFlameBall::enter_);
BOTW_EXPORT(0x02640d08, &GanonFlameBall::leave_);
BOTW_EXPORT(0x02640f00, &GanonFlameBall::handleMessage_);
BOTW_EXPORT(0x02641b64, &GanonFlameBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
