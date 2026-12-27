// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3Fill(void* base, u32 offset, u32 val) {
    fieldAt<be<u32>>(base, offset) = val;
    fieldAt<be<u32>>(base, offset + 4u) = val;
    fieldAt<be<u32>>(base, offset + 8u) = val;
}
#endif

void initParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x027bf8d8u);
    fieldAt<be<s32>>(pack, 0x680u) = 0;
}

void finalizeParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027bf974u, 0u, 0u);
}

} // namespace

NPCRoot* NPCRoot::construct(NPCRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCRoot*>(kOperatorNew, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101313c8u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    initSafeString(self, 0x28u);
    initSafeString(self, 0x30u);
    fieldAt<be<u32>>(self, 0x38u) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x54u, 3u, 0x48u, 0x027c031cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x12cu);

    const u32 val_0f90 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f90u>());
    const u32 val_0f94 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
    initVec3Fill(self, 0x138u, val_0f90);
    initVec3Fill(self, 0x144u, val_0f90);
    initVec3Fill(self, 0x150u, val_0f94);
    fieldAt<sead::Vector3f>(self, 0x15cu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();

    fieldAt<be<u32>>(self, 0x174u) = 0u;
    fieldAt<u8>(self, 0x178u) = 0u;
    fieldAt<u8>(self, 0x179u) = 0u;
    fieldAt<u8>(self, 0x17au) = 0u;
    fieldAt<u8>(self, 0x17bu) = 0u;
    fieldAt<u8>(self, 0x17cu) = 1u;
    fieldAt<be<u32>>(self, 0x18cu) = 0u;

    fieldAt<be<u32>>(self, 0x190u) = 0x10130d8cu;
    fieldAt<be<u32>>(self, 0x194u) = botw::host_to_guest(self);
    fieldAt<be<u16>>(self, 0x198u) = 0u;
    fieldAt<be<s16>>(self, 0x19au) = -1;
    fieldAt<be<u32>>(self, 0x19cu) = 0x027bdd68u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xfeeebd7fu) != 0u)
        botw::abi::call<void>(0x027b8480u, this);

    if (fieldAt<u8>(rawPtr(mActor), 0x54u) != 1u)
        fieldAt<u8>(this, 0x17cu) = 1u;

    {
        botw::GuestLocal<sead::SafeString> check_name(rodataStr<0x10131020u>(""));
        const auto* actor = rawPtr(mActor);
        const auto* actor_name =
            reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(actor) + 4u);
        if (actor_name->isEqual(*check_name)) {
            if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu))) {
                fieldAt<be<u32>>(sub38c, 0x258u) =
                    static_cast<u32>(fieldAt<be<u32>>(sub38c, 0x25cu));
            }
        }
    }

    void* npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
    if (npc == nullptr || static_cast<s32>(fieldAt<be<s32>>(npc, 0xb7cu)) != 4 ||
        static_cast<s32>(fieldAt<be<s32>>(npc, 0x8e8u)) < 3) {
        fieldAt<be<u32>>(this, 0x174u) = 0u;
        botw::abi::call<void>(0x027b8848u, this);
        virtualCall<void>(this, 0xcu, 33u);
        return;
    }

    if (void* sub404 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x404u))) {
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                              0x37u, reinterpret_cast<u8*>(sub404) + 0x160u, 0u);
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                              0x38u, reinterpret_cast<u8*>(sub404) + 0x160u, 0u);
    }

    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>()))
        botw::abi::call<void>(0x035fed0cu, mgr, rawPtr(mActor), 0u);

    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initParamPack(pack.ptr());
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013105cu>(""));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x15cu), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131068u>(""));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x168u), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131030u>(""));
        const f32 val_f = static_cast<f32>(static_cast<s32>(fieldAt<be<s32>>(this, 0x174u)));
        pack->addFloat(val_f, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131084u>(""));
        pack->addBool(true, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131098u>(""));
        pack->addBool(false, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013103cu>(""));
        pack->addBool(fieldAt<u8>(this, 0x17au) != 0u, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131074u>(""));
        pack->addActor(fieldAt<ksys::act::BaseProcLink>(this, 0x3cu), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131050u>(""));
        pack->addInt(static_cast<s32>(fieldAt<be<s32>>(this, 0x18cu)), *key, -1);
    }
    aiChangeChildRaw(this, rodataStr<0x10131018u>(""), pack.ptr());
    finalizeParamPack(pack.ptr());
}

void NPCRoot::leave_() {
    fieldAt<u8>(this, 0x17bu) = 0u;
    const auto* zero_vec = botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(this, 0x180u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x0u));
    fieldAt<be<u32>>(this, 0x184u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x4u));
    fieldAt<be<u32>>(this, 0x188u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x8u));

    if (static_cast<u16>(
            fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u)), 0x16u)) != 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x48u) != 0u) {
        const u32 val_f94 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
        const u32 val_f90 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f90u>());
        fieldAt<be<u32>>(this, 0x138u) = val_f94;
        fieldAt<be<u32>>(this, 0x13cu) = val_f94;
        fieldAt<be<u32>>(this, 0x140u) = val_f90;
        botw::abi::call<void>(0x027ba598u, this, reinterpret_cast<u8*>(this) + 0x48u);
    }

    {
        botw::GuestLocal<sead::SafeString> pattern(rodataStr<0x10131304u>(""));
        const auto* str_ptr = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 1u, 0u);
        if (str_ptr->findIndex(*pattern) != -1)
            botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1013131cu>(""), 1u, 1u, 0u);
    }

    botw::GuestLocal<sead::SafeString> check_name(rodataStr<0x1013130cu>(""));
    const auto* actor = rawPtr(mActor);
    const auto* actor_name =
        reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(actor) + 4u);
    if (actor_name->isEqual(*check_name)) {
        if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu))) {
            fieldAt<be<u32>>(sub38c, 0x258u) =
                static_cast<u32>(fieldAt<be<u32>>(sub38c, 0x258u)) | 0x00100000u;
        }
    }
}

bool NPCRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x08000034u)
        return false;

    if (void* npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u))) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1013138cu>("")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x10131384u>(""))) {
            botw::GuestLocal<sead::FixedSafeString<64>> str(0x10130c7cu);
            void* sub390 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
            virtualCall<void>(sub390, 0xcu, 20u, str.ptr(), 0u);
            char* dst = rawPtr(fieldAt<gptr<char>>(npc, 0x714u));
            str->callAssureTermination();
            const char* src = str->cstr();
            if (dst != src) {
                s32 len = str->calcLength();
                const s32 cap = static_cast<s32>(fieldAt<be<s32>>(npc, 0x71cu));
                if (len >= cap)
                    len = cap - 1;
                botw::abi::call<void>(0x04004fd0u, dst, src, static_cast<u32>(len), 0u);
                dst[len] = '\0';
            }
        }
        setRootAiFlag(5u);
    }
    aiChangeChildRaw(this, rodataStr<0x10131398u>(""), nullptr);
    return true;
}

void NPCRoot::onPreDelete() { botw::abi::call<void>(0x02b4199cu, rawPtr(mActor)); }

void NPCRoot::loadParams_() {
    getStaticParam(&mReleaseInterest2Time_s, "ReleaseInterest2Time");
    getStaticParam(&mPlayerHitVelocity_s, "PlayerHitVelocity");
    getStaticParam(&mStaggerUpperASName_s, "StaggerUpperASName");
    getStaticParam(&mStaggerUpperRunASName_s, "StaggerUpperRunASName");
}

bool NPCRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10130cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10130cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130bd4u>>(type);
}

bool NPCRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027b80bc, &NPCRoot::construct);
BOTW_EXPORT(0x027b8bcc, &NPCRoot::enter_);
BOTW_EXPORT(0x027bd778, &NPCRoot::leave_);
BOTW_EXPORT(0x027bdaac, &NPCRoot::loadParams_);
BOTW_EXPORT(0x027bdb60, &NPCRoot::handleMessage_);

BOTW_EXPORT(0x027c0098, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c0260, &NPCRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027c04cc, &NPCRoot::hasPreDeleteCb);

BOTW_EXPORT(0x027bdd60, &NPCRoot::onPreDelete);

} // namespace uking::ai
