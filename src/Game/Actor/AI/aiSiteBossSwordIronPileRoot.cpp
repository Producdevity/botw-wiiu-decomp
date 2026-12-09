// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordIronPileRoot.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"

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

BOTW_EXPORT(0x028e1560, &SiteBossSwordIronPileRoot::init_);
BOTW_EXPORT(0x028e24a4, &SiteBossSwordIronPileRoot::leave_);
BOTW_EXPORT(0x028e25f0, &SiteBossSwordIronPileRoot::loadParams_);
BOTW_EXPORT(0x028e291c, &SiteBossSwordIronPileRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
