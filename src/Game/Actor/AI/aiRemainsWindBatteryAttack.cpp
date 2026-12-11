#include "Game/Actor/AI/aiRemainsWindBatteryAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BeamActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486470u, 0x10486474u, 0x10149f54u>;

struct BatteryActorView {
    BOTW_PAD(0x0, 0x330);
    gptr<void> model330;
};
BOTW_CHECK_OFFSET(BatteryActorView, model330, 0x330);

struct SpawnCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> param10;
};
BOTW_CHECK_OFFSET(SpawnCtxView, param10, 0x10);

struct BatterySpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tailStr{};
};
BOTW_CHECK_OFFSET(BatterySpawnPack, inner, 0x4);
BOTW_CHECK_OFFSET(BatterySpawnPack, tailStr, 0xc8);

} // namespace

bool RemainsWindBatteryAttack::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0267ac60u, this, heap) == 0u)
        return false;

    auto* actor = reinterpret_cast<BatteryActorView*>(rawPtr(mActor));

    botw::GuestLocal<BatterySpawnPack> pack;
    pack->header = 0u;
    pack->tailStr = rodataStr<0x10149f64u>("");
    botw::abi::call<void>(0x031f9818u, pack->inner);
    botw::abi::call<void>(0x037b55fcu, pack.ptr(), actor);

    for (u32 i = 0; i < 5u; ++i) {
        void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* spawn_ctx =
            reinterpret_cast<SpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr,
                                               rodataStr<0x10149f7cu>("GuardianBeam_RemainsWind"),
                                               rawPtr(spawn_ctx->param10), pack.ptr(), 1u, 0u);
        if (spawned == nullptr)
            continue;

        if (void* beam = dynamicCast<BeamActorTypeNode>(spawned, 0xe8u)) {
            botw::abi::call<void>(0x02002b4cu, beam, actor);
            botw::GuestLocal<sead::SafeString> head(rodataStr<0x10149f74u>("Head"));
            botw::abi::call<void>(0x02002a38u, beam, actor, head.ptr());
            botw::abi::call<void>(0x0378dce8u, mLinks20 + i * 12u, beam, 0u);
        }
    }

    if (void* model = rawPtr(actor->model330)) {
        botw::GuestLocal<sead::SafeString> head(rodataStr<0x10149f74u>("Head"));
        botw::abi::call<void>(0x0398863cu, mModelNode60, model, head.ptr());
    }
    return true;
}

void RemainsWindBatteryAttack::leave_() { botw::abi::call<void>(0x0267ac70u, this); }

bool RemainsWindBatteryAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d79cu, 0x1048d798u, 0x10149f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c358u, 0x1048c354u, 0x10149f04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10149ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10149ee4u>>(type);
}

void RemainsWindBatteryAttack::loadParams_() {
    botw::abi::call<void>(0x0267ac74u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0286cccc, &RemainsWindBatteryAttack::init_);
BOTW_EXPORT(0x0286d96c, &RemainsWindBatteryAttack::leave_);
BOTW_EXPORT(0x0286d970, &RemainsWindBatteryAttack::loadParams_);
BOTW_EXPORT(0x0286e0a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0286e0e4, &aiPostLeave);
BOTW_EXPORT(0x0286e0f0, &RemainsWindBatteryAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
