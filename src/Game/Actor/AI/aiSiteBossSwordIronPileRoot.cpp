// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordIronPileRoot.h"
#include "Game/Actor/messageHelpers.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1015aca0u>;

struct ActorCreateParam {
    be<u32> flags{};
    u8 param_pack[0xC4]{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(ActorCreateParam, 0xCC);

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0C);

void acquireIronPileLink(const SiteBossSwordIronPileRoot* self, ActorLinkLocal* out) {
    out->acquired = 0;
    out->actor = 0;
    out->flag = 0;
    if (fieldAt<be<s32>>(self, 0x78) != -1) {
        void* unit = rawPtr(fieldAt<gptr<void>>(self, 0x74));
        void* lock = botw::abi::call<void*>(0x0378d87cu, unit);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(self, 0x74)),
                                            static_cast<s32>(fieldAt<be<s32>>(self, 0x78)),
                                            static_cast<u32>(fieldAt<be<u8>>(self, 0x7C)));
        if (proc != nullptr) {
            void* actor = dynamicCast<ActorTypeNode>(proc, 0xE8u);
            botw::abi::call<void>(0x031f9dc0u, out, actor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, out, nullptr);
    }
}

void addIntParam(void* pack, s32 value, const char* key_str) {
    botw::GuestLocal<be<s32>> val(value);
    botw::GuestCString cs(key_str);
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    botw::abi::call<void>(0x031f9870u, pack, val.ptr(), key.ptr(), 4, 0);
}

} // namespace

SiteBossSwordIronPileRoot* SiteBossSwordIronPileRoot::construct(SiteBossSwordIronPileRoot* self,
                                                                const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SiteBossSwordIronPileRoot*>(kOperatorNew, 0x90u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015add4u);
    self->mFallWaitCount_s = nullptr;
    self->mFallSpeed_s = nullptr;
    self->mSlopeRate_s = nullptr;
    self->mAddAtkPower_m = nullptr;
    self->mAttackPower_m = nullptr;
    self->mAttackPowerForPlayer_m = nullptr;
    self->mAtMinDamage_m = nullptr;
    self->mActorName_m.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    self->mActorName_m.mVtable = gptr<const void>::from_raw(0x10263910u);
    self->mFlag45 = 0u;
    self->mFlag44 = 0u;
    self->mFlag46 = 0u;
    self->mField48 = 0.0f;
    self->mAngle = 0.0f;
    self->mWaitTimer0 = 0.0f;
    self->mWaitTimer1 = 0.0f;
    self->mField58 = 0.0f;
    for (u32 off = 0x50u; off <= 0x70u; off += 4u)
        fieldAt<be<f32>>(self, off) = 0.0f;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x74u));
    botw::abi::call<void>(0x04211384u, &fieldAt<u8>(self, 0x80u), 0x10u);
    for (u32 off = 0x80u; off < 0x90u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SiteBossSwordIronPileRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db8cu, 0x1048db88u, 0x1015ac90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ac80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ac70u>>(type);
}

bool SiteBossSwordIronPileRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<bool>(0x0294ba8cu, this, heap))
        return true;

    botw::GuestLocal<ActorCreateParam> param;
    param->flags = 0;
    param->vtable = 0x1015acb0u;
    botw::abi::call<void>(0x031f9818u, param->param_pack);

    addIntParam(param->param_pack, static_cast<s32>(*mAttackPower_m), "AttackPower");
    addIntParam(param->param_pack,
                static_cast<s32>(*mAttackPowerForPlayer_m) + static_cast<s32>(*mAddAtkPower_m),
                "AttackPowerForPlayer");
    addIntParam(param->param_pack, static_cast<s32>(*mAtMinDamage_m), "AtMinDamage");

    virtualCall<void>(&mActorName_m, 0x04u, 2);
    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
    void* global_ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
    void* sub_ctx = rawPtr(fieldAt<gptr<void>>(global_ctx, 0x10));
    void* proc =
        botw::abi::call<void*>(0x037b5cb8u, mgr, mActorName_m.cstr(), sub_ctx, param.ptr(), 1, 0);
    if (proc != nullptr)
        botw::abi::call<void>(0x0378dce8u, &fieldAt<u8>(this, 0x74), proc, 0);

    return true;
}

struct IronPileActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(IronPileActorView, mPhysics, 0xf4);

void SiteBossSwordIronPileRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 wait_count = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mFallWaitCount_s)));
    mField58 = -1.0f;
    mWaitTimer1 = wait_count;
    mField48 = 0.0f;
    mWaitTimer0 = wait_count;
    mAngle = randomF32(globalRandom()) * 6.2831854820251465f;
    auto* actor = reinterpret_cast<const IronPileActorView*>(rawPtr(mActor));
    if (void* phys = rawPtr(actor->mPhysics)) {
        botw::abi::call<void>(0x03489294u, phys, 2u);
        const void* vec = &botw::global_at<u8, 0x10549dd0u>();
        constexpr f32 kEps = 1.1920928955078125e-07f;
        botw::abi::call<void>(0x03489708u, phys, vec, kEps);
        botw::abi::call<void>(0x03489868u, phys, vec, kEps);
    }
    aiChangeChildRaw(this, rodataStr<0x1015ad00u>("\345\276\205\346\251\237"));
    mFlag44 = 0u;
    mFlag46 = 0u;
    mFlag45 = 0u;
}

void SiteBossSwordIronPileRoot::calc_() {
    if (mFlag44 != 0u) {
        mFlag45 = 0u;
        if (botw::abi::call<bool>(0x0378da88u, &fieldAt<u8>(this, 0x74u))) {
            void* actor = rawPtr(mActor);
            if (botw::abi::call<bool>(0x0378af4cu, actor))
                botw::abi::call<void>(0x0378b19cu, actor, 0);
            botw::GuestLocal<ActorLinkLocal> link_holder;
            acquireIronPileLink(this, link_holder.ptr());
            if (botw::abi::call<bool>(0x030e0facu, link_holder.ptr()))
                botw::abi::call<void>(0x030e0bd0u, link_holder.ptr(), 0);
            botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
        }
        botw::abi::call<void>(0x028e13a4u, this);
        aiChangeChildRaw(this, rodataStr<0x1015ad38u>(""));
        return;
    }

    const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x1015acfcu>());
    if (mFlag46 != 0u && botw::abi::call<bool>(0x0378da88u, &fieldAt<u8>(this, 0x74u))) {
        botw::GuestLocal<ActorLinkLocal> link_holder;
        acquireIronPileLink(this, link_holder.ptr());
        if (botw::abi::call<bool>(0x030e0facu, link_holder.ptr())) {
            void* obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 127u);
            if (obj != nullptr && virtualCall<bool>(obj, 0u, 2u)) {
                if (botw::abi::call<bool>(0x0378af4cu, rawPtr(mActor)))
                    botw::abi::call<void>(0x028e17d8u, this);
            } else {
                botw::abi::call<void>(0x028e13a4u, this);
            }
            botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x028e13a4u, this);
            void* obj = virtualCall<void*>(rawPtr(mActor), 0xe8u, 127u);
            if (obj == nullptr || virtualCall<bool>(obj, 0u, 2u)) {
                const u32 val_68 = static_cast<u32>(botw::global_at<be<u32>, 0x1015ad1cu>());
                const u32 val_70 = static_cast<u32>(botw::global_at<be<u32>, 0x1015acf4u>());
                fieldAt<be<u32>>(this, 0x68u) = val_68;
                fieldAt<be<u32>>(this, 0x70u) = val_70;
                fieldAt<be<u32>>(this, 0x6cu) = val_68;
                botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x037924b4u, &fieldAt<u8>(this, 0x68u));
                if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > threshold)) {
                    aiChangeChildRaw(this, rodataStr<0x1015ad38u>(""));
                    botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
                    return;
                }
                botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
            }
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1015ad50u>("")) && mFlag45 != 0u) {
        mFlag45 = 0u;
        botw::abi::call<void>(0x028e182cu, this);
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1015ad40u>(""))) {
        botw::abi::call<void>(0x037924b4u, &mWaitTimer0);
        if (!(static_cast<f32>(mWaitTimer0) > threshold)) {
            botw::abi::call<void>(0x028e1a5cu, this);
            aiChangeChildRaw(this, rodataStr<0x1015ad48u>(""));
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1015ad48u>(""))) {
        botw::abi::call<void>(0x028e1a6cu, this);
        botw::GuestLocal<sead::Vector3f> fall_pos;
        if (botw::abi::call<bool>(0x028e1d38u, this, fall_pos.ptr())) {
            botw::abi::call<void>(0x028e1ef0u, this, fall_pos.ptr());
            aiChangeChildRaw(this, rodataStr<0x1015ad50u>(""));
        }
    }
}

void SiteBossSwordIronPileRoot::leave_() {
    if (!botw::abi::call<bool>(0x0378af4cu, rawPtr(mActor)))
        return;
    botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0);
    if (!botw::abi::call<bool>(0x0378da88u, &fieldAt<u8>(this, 0x74)))
        return;
    botw::GuestLocal<ActorLinkLocal> link_holder;
    acquireIronPileLink(this, link_holder.ptr());
    if (botw::abi::call<bool>(0x030e0facu, link_holder.ptr()))
        botw::abi::call<void>(0x030e0bd0u, link_holder.ptr(), 0);
    botw::abi::call<void>(0x031f9d70u, link_holder.ptr(), 2u);
}

void SiteBossSwordIronPileRoot::loadParams_() {
    getStaticParam(&mFallWaitCount_s, "FallWaitCount");
    getStaticParam(&mFallSpeed_s, "FallSpeed");
    getStaticParam(&mSlopeRate_s, "SlopeRate");
    getMapUnitParam(&mAddAtkPower_m, "AddAtkPower");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mActorName_m, "ActorName");
}

bool SiteBossSwordIronPileRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kSimpleMessage = 0x08000004u;
    constexpr u32 kVanishMessage = 0x03000007u;
    constexpr u32 kFallMessage = 0x0800005bu;
    if (message == nullptr || uking::actor::hasReceiverIndex(message))
        return false;
    if (uking::actor::getMessageType(message) == kSimpleMessage ||
        uking::actor::getMessageType(message) == kVanishMessage) {
        mFlag44 = 1;
        return true;
    }
    if (uking::actor::getMessageType(message) == kFallMessage) {
        mFlag45 = 1;
        return true;
    }
    return false;
}

BOTW_EXPORT(0x028e11d0, &SiteBossSwordIronPileRoot::construct);
BOTW_EXPORT(0x028e1560, &SiteBossSwordIronPileRoot::init_);
BOTW_EXPORT(0x028e16bc, &SiteBossSwordIronPileRoot::enter_);
BOTW_EXPORT(0x028e1fdc, &SiteBossSwordIronPileRoot::calc_);
BOTW_EXPORT(0x028e24a4, &SiteBossSwordIronPileRoot::leave_);
BOTW_EXPORT(0x028e25f0, &SiteBossSwordIronPileRoot::loadParams_);
BOTW_EXPORT(0x028e291c, &SiteBossSwordIronPileRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028e2724, &SiteBossSwordIronPileRoot::handleMessage_);

} // namespace uking::ai
