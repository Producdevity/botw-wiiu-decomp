// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AssassinMiddleRoot* AssassinMiddleRoot::construct(AssassinMiddleRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AssassinMiddleRoot*>(detail::allocObject(0x22cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100d12a0u);

    detail::writeField<u32>(self, 0x130, 0u);
    detail::writeGuestPtr(self, 0x134, 0x10263a00u);
    detail::writeGuestPtr(self, 0x138, 0x10263910u);
    detail::writeGuestPtr(self, 0x13c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x140, 0x10263910u);
    detail::writeField<u32>(self, 0x144, 0u);

    botw::abi::call<void>(0x03124ee4u, detail::addOffset(self, 0x148));
    detail::writeGuestPtr(self, 0x154, 0x100d1408u);
    detail::writeField<u16>(self, 0x158, 0xffffu);
    detail::writeField<u16>(self, 0x15a, 0xffffu);
    for (s32 off = 4; off <= 0x30; off += 4)
        detail::writeField<u32>(self, 0x158 + off, detail::readGlobal<u32>(0x10549860u + off));
    detail::writeField<u32>(self, 0x18c, detail::readGlobal<u32>(0x10549e00u));
    detail::writeField<u32>(self, 0x190, detail::readGlobal<u32>(0x10549e04u));
    detail::writeField<u32>(self, 0x194, detail::readGlobal<u32>(0x10549e08u));

    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x198));

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x20c, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x210, 0x08000008u);
    detail::writeField<u8>(self, 0x214, 0u);
    detail::writeGuestPtr(self, 0x218, 0x100d117cu);
    detail::writeGuestPtr(self, 0x218, 0x100d1194u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x21c));
    detail::writeField<u32>(self, 0x228, 0u);
    return self;
}

void AssassinMiddleRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mPodModelUnitIdx_s, "PodModelUnitIdx");
    getStaticParam(&mPodNodeName_s, "PodNodeName");
    getStaticParam(&mSheathOffset_s, "SheathOffset");
    getStaticParam(&mMagicUsePartsName_s, "MagicUsePartsName");
}

bool AssassinMiddleRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

void AssassinMiddleRoot::calc_() {
    u8* self_bytes = reinterpret_cast<u8*>(this);
    if (fieldAt<u8>(this, 0x198u) == 0u) {
        botw::abi::call<void>(0x03124a4cu, self_bytes + 0x198u, &mPodNodeName_s);
        botw::abi::call<void>(0x02000afcu, self_bytes + 0x1d0u,
                              botw::global_ptr_at<u8, 0x10549dd0u>(), rawPtr(mSheathOffset_s));
        botw::abi::call<void>(0x0379888cu, rawPtr(mActor), self_bytes + 0x198u, 0u);
    }

    if (fieldAt<u8>(this, 0x148u) == 0u) {
        botw::abi::call<void>(0x025008d8u, self_bytes + 0x148u,
                              static_cast<s32>(*rawPtr(mPodModelUnitIdx_s)));
        using EnemyActorType =
            sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x100d11dcu>;
        void* enemy_actor = dynamicCast<EnemyActorType>(rawPtr(mActor), 0xe8u);
        if (enemy_actor != nullptr) {
            const u32 mgr_arg = virtualCall<u32>(enemy_actor, 0xe8u, 97u);
            void* sub_actor = botw::abi::call<void*>(0x033bccd8u, mgr_arg, 0u);
            using SubActorType =
                sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x100d11ccu>;
            if (void* casted_sub = dynamicCast<SubActorType>(sub_actor, 0xe8u);
                casted_sub != nullptr) {
                void* comp_39c = rawPtr(fieldAt<gptr<void>>(casted_sub, 0x39cu));
                void* comp_78 = rawPtr(fieldAt<gptr<void>>(comp_39c, 0x78u));
                const u32 count = static_cast<u32>(fieldAt<be<u32>>(comp_78, 0x240u));
                const u32 elem_idx = (count > 9u) ? 9u : 0u;
                void* elem_arr = rawPtr(fieldAt<gptr<void>>(comp_78, 0x244u));
                void* elem = rawPtr(reinterpret_cast<gptr<void>*>(elem_arr)[elem_idx]);
                const u32 val_bits = static_cast<u32>(fieldAt<be<u32>>(elem, 0x3cu));
                fieldAt<be<u32>>(this, 0x194u) = val_bits;
                fieldAt<be<u32>>(this, 0x18cu) = val_bits;
                fieldAt<be<u32>>(this, 0x190u) = val_bits;
                botw::abi::call<void>(0x0379888cu, rawPtr(mActor), self_bytes + 0x148u, 0u);
            }
        }
    }

    botw::abi::call<void>(0x025e7950u, this);
}

void AssassinMiddleRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool AssassinMiddleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b480u, 0x1048b484u, 0x100d11acu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d115cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d114cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d113cu>>(type);
}

BOTW_EXPORT(0x02500600, &AssassinMiddleRoot::construct);
BOTW_EXPORT(0x02500a94, &AssassinMiddleRoot::loadParams_);

BOTW_EXPORT(0x025008d0, &AssassinMiddleRoot::init_);
BOTW_EXPORT(0x025008e8, &AssassinMiddleRoot::calc_);
BOTW_EXPORT(0x02500a90, &AssassinMiddleRoot::leave_);
BOTW_EXPORT(0x02501348, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02501500, &AssassinMiddleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
