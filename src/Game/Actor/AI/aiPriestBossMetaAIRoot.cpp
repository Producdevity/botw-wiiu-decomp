// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossMetaAIRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct PriestBossActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x164);
    gptr<void> mField38C{};
};
BOTW_CHECK_OFFSET(PriestBossActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(PriestBossActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(PriestBossActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(PriestBossActorView, mField38C, 0x38c);

struct PriestBossInitArg {
    be<f32> mPosX{};
    be<f32> mPosY{};
    be<f32> mPosZ{};
    gptr<ksys::act::Actor> mActor{};
    gptr<sead::SafeString> mBowActorName{};
    gptr<sead::SafeString> mWeaponActorName{};
    gptr<sead::SafeString> mThunderActorName{};
};
BOTW_CHECK_SIZE(PriestBossInitArg, 0x1c);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

struct SafeStringEntry {
    gptr<const char> mStringTop{};
    gptr<const void> mVtbl{};
};
BOTW_CHECK_SIZE(SafeStringEntry, 0x08);

} // namespace

PriestBossMetaAIRoot* PriestBossMetaAIRoot::construct(PriestBossMetaAIRoot* self,
                                                      const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossMetaAIRoot*>(kOperatorNew, 0xd0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0282fdd4u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10140e04u);

    fieldAt<be<u32>>(self, 0x2cu) = 0u;
    fieldAt<be<u32>>(self, 0x30u) = 0u;
    for (u32 off : {0x34u, 0x3cu, 0x44u, 0x4cu, 0x58u}) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    fieldAt<be<u32>>(self, 0x54u) = 0u;

    const u32 actor_sub = self->mActor.raw() + 0x3d4u;
    const be<u32> f1_bits = *botw::guest_to_host<const be<u32>>(0x10140d24u);
    const be<u32> f2_bits = *botw::guest_to_host<const be<u32>>(0x10140d28u);

    fieldAt<be<u32>>(self, 0x60u) = actor_sub;
    fieldAt<be<u32>>(self, 0x64u) = 0x080000d7u;
    fieldAt<u8>(self, 0x68u) = 0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x10140c94u;
    fieldAt<be<u32>>(self, 0x70u) = f1_bits;
    fieldAt<be<u32>>(self, 0x74u) = f1_bits;
    fieldAt<be<u32>>(self, 0x78u) = 0u;
    fieldAt<u8>(self, 0x7cu) = 0u;
    fieldAt<be<u32>>(self, 0x80u) = 0u;

    fieldAt<be<u32>>(self, 0x84u) = actor_sub;
    fieldAt<be<u32>>(self, 0x88u) = 0x080000dau;
    fieldAt<u8>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x10140cacu;
    fieldAt<be<u32>>(self, 0x94u) = 0u;
    fieldAt<be<u32>>(self, 0xa4u) = 0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xacu);

    fieldAt<be<u32>>(self, 0xb8u) = f1_bits;
    fieldAt<be<u32>>(self, 0xbcu) = f1_bits;
    fieldAt<be<u32>>(self, 0xc0u) = f2_bits;
    fieldAt<be<u32>>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0u;
    fieldAt<be<u32>>(self, 0xccu) = 0xffffffffu;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PriestBossMetaAIRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4a4u, 0x1048d4a8u, 0x10140cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x10140bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140bd4u>>(type);
}

bool PriestBossMetaAIRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x028303c4u, this, heap))
        return false;

    auto* actor = reinterpret_cast<const PriestBossActorView*>(rawPtr(mActor));
    botw::GuestLocal<PriestBossInitArg> arg;
    arg->mPosX = quietCopyF32(actor->mPosX);
    arg->mPosY = quietCopyF32(actor->mPosY);
    arg->mPosZ = quietCopyF32(actor->mPosZ);
    arg->mActor = mActor;
    arg->mBowActorName = &mBowActorName_s;
    arg->mWeaponActorName = &mWeaponActorName_s;
    arg->mThunderActorName = &mThunderActorName_s;

    void* mgr = botw::abi::call<void*>(0x02b49f08u, heap);
    mBossMgr = mgr;
    if (!mgr || !botw::abi::call<bool>(0x02b4a09cu, mgr, heap, arg.ptr()))
        return false;

    *mBossMgr_a = mBossMgr;
    *mLife_a = *mLife_s;
    *mMaxLife_a = *mLife_s;
    return true;
}

void PriestBossMetaAIRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028303ccu, this, params);
    mPhase = *mPriestBossStartPhase_m;
    const u32 idx = static_cast<u32>(static_cast<s32>(mPhase));
    auto* table = botw::global_at<SafeStringEntry[5], 0x104e87fcu>();
    SafeStringEntry* entry = idx < 5u ? &table[idx] : &table[0];
    virtualCall<void>(entry, 0x04u, 2u);
    aiChangeChildRaw(this, rawPtr(entry->mStringTop));
    auto* actor = reinterpret_cast<const PriestBossActorView*>(rawPtr(mActor));
    if (void* sub = rawPtr(actor->mField38C)) {
        botw::abi::call<void>(0x0317f638u, sub);
    }
    mFieldCC = -1;
}

void PriestBossMetaAIRoot::loadParams_() {
    botw::abi::call<void>(0x02830000u, this); // uking::ai::PriestBossMeta::loadParams_
    getStaticParam(&mLife_s, "Life");
    getStaticParam(&mPlayerRecoverFromFallFrames_s, "PlayerRecoverFromFallFrames");
    getStaticParam(&mBowActorName_s, "BowActorName");
    getStaticParam(&mArrowActorName_s, "ArrowActorName");
    getStaticParam(&mWeaponActorName_s, "WeaponActorName");
    getStaticParam(&mThunderActorName_s, "ThunderActorName");
    getMapUnitParam(&mPriestBossStartPhase_m, "PriestBossStartPhase");
    getMapUnitParam(&mUniqueNameMessageLabel_m, "UniqueNameMessageLabel");
}

BOTW_EXPORT(0x028303d8, &PriestBossMetaAIRoot::construct);
BOTW_EXPORT(0x02831448, &PriestBossMetaAIRoot::init_);
BOTW_EXPORT(0x02831534, &PriestBossMetaAIRoot::enter_);
BOTW_EXPORT(0x02831da8, &PriestBossMetaAIRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0283167c, &PriestBossMetaAIRoot::loadParams_);

} // namespace uking::ai
