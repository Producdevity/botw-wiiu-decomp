#include "Game/Actor/AI/aiPriestBossIronBallRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ActorSub3b0View {
    BOTW_PAD(0x00, 0x26);
    be<u16> flags{};
};
BOTW_CHECK_OFFSET(ActorSub3b0View, flags, 0x26);

struct IronBallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> physBody{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> posX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> posY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> posZ{};
    BOTW_PAD(0x228, 0x13c);
    be<u32> flags364{};
    BOTW_PAD(0x368, 0x48);
    gptr<ActorSub3b0View> sub3b0{};
};
BOTW_CHECK_OFFSET(IronBallActorView, physBody, 0xf4);
BOTW_CHECK_OFFSET(IronBallActorView, posX, 0x204);
BOTW_CHECK_OFFSET(IronBallActorView, posY, 0x214);
BOTW_CHECK_OFFSET(IronBallActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(IronBallActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(IronBallActorView, sub3b0, 0x3b0);

struct OwnerView {
    BOTW_PAD(0x00, 0x2ec);
    u8 flag2ec{};
};
BOTW_CHECK_OFFSET(OwnerView, flag2ec, 0x2ec);

struct GlobalCtxView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> field10{};
};
BOTW_CHECK_OFFSET(GlobalCtxView, field10, 0x10);

struct IronBallInitActorView {
    BOTW_PAD(0x00, 0x70c);
    gptr<void> field70c{};
};
BOTW_CHECK_OFFSET(IronBallInitActorView, field70c, 0x70c);

struct SpawnParamPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(SpawnParamPack, 0xcc);

using SpawnedTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x1013fb00u>;
using IronBallActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x1013fa78u>;

} // namespace

bool PriestBossIronBallRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x027fea28u, this, heap) == 0u)
        return false;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        botw::GuestLocal<SpawnParamPack> pack{};
        pack.ptr()->header0 = 0u;
        pack.ptr()->tailC8 = 0x1013fa58u;
        botw::abi::call<void>(0x031f9818u, pack.ptr()->body);

        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam24));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb60u>("Param0"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam28));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb78u>("Param1"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }
        {
            botw::GuestLocal<be<u32>> val(*rawPtr(mParam2c));
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013fb6cu>("Param2"));
            botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 0u);
        }

        virtualCall<void>(&mActorName34, 0x4u, 2);
        auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* ctx =
            reinterpret_cast<GlobalCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, mActorName34.cstr(),
                                               rawPtr(ctx->field10), pack.ptr(), 1u, 0u);
        if (spawned != nullptr) {
            botw::abi::call<void>(0x0378dce8u, &mSub3c, spawned, 0u);
            if (void* iron_ball = dynamicCast<SpawnedTypeNode>(spawned, 0xe8u)) {
                botw::abi::call<void>(0x020050fcu, iron_ball, rawPtr(mActor));
            }
        }
    }

    auto* actor = reinterpret_cast<IronBallInitActorView*>(
        dynamicCast<IronBallActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (!actor)
        return false;

    actor->field70c = &mSub1a0;
    return true;
}

void PriestBossIronBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));

    auto* actor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
    mFlag1b4 = 0;
    mField48 = 0;
    if (auto* sub = rawPtr(actor->sub3b0))
        sub->flags = static_cast<u16>(static_cast<u16>(sub->flags) & ~1u);
    botw::abi::call<void>(0x02b63234u, actor, 0, 0);

    void* physBody = rawPtr(reinterpret_cast<IronBallActorView*>(rawPtr(mActor))->physBody);
    if (physBody != nullptr)
        botw::abi::call<void>(0x03489294u, physBody, 0);

    vcallSelf<void, 0x124u>(this);

    if (physBody != nullptr && !(static_cast<f32>(mField1b0) > 0.0f))
        mField1b0 = botw::abi::call<f32>(0x0348cd20u, physBody);

    mLinkC8.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mLinkC8);
    virtualCall<void>(&mLinkC8, 0x20u, 2);

    mLink58.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mLink58);
    virtualCall<void>(&mLink58, 0x20u, 2);

    vcallSelf<void, 0x154u>(this);

    if (void* body = botw::abi::call<void*>(0x03798e3cu, rawPtr(mActor))) {
        constexpr f32 kEps = 1.1920928955078125e-07f;
        void* axis = botw::global_ptr_at<u8, 0x10549dd0u>();
        botw::abi::call<void>(0x03489708u, body, axis, kEps);
        botw::abi::call<void>(0x03489868u, body, axis, kEps);
    }

    botw::abi::call<void>(0x02828118u, this);
    botw::abi::call<void>(0x02b665f8u, rawPtr(mActor), 1.0f);
    botw::abi::call<void>(0x0282818cu, this);
    botw::abi::call<void>(0x037ad824u, actor, 4);
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x00010000u;

    auto* owner = botw::abi::call<OwnerView*>(0x027fe888u, this);
    if (owner != nullptr && owner->flag2ec != 0) {
        auto* curActor = reinterpret_cast<IronBallActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = curActor->posX;
        pos->y = curActor->posY;
        pos->z = curActor->posZ;
        vcallSelf<void, 0x15cu>(this, 0, pos.ptr(), 0);
    }
}

bool PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d408u, 0x1048d404u, 0x1013faf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013fa48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013fa28u>>(type);
}

BOTW_EXPORT(0x02827edc, &PriestBossIronBallRoot::init_);
BOTW_EXPORT(0x028282c8, &PriestBossIronBallRoot::enter_);
BOTW_EXPORT(0x0282ad20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ad5c, &aiPostLeave);
BOTW_EXPORT(0x0282ad7c, &PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
