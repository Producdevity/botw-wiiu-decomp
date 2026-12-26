// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {
struct FixedSafeString32 {
    gptr<char> mStringTop{};
    be<u32> mVtable{};
    be<s32> mBufferSize{};
    char mBuffer[32]{};
};
BOTW_CHECK_SIZE(FixedSafeString32, 0x2c);
} // namespace

void AssassinBossFirstBattle::destroy(AssassinBossFirstBattle* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100cde48u);
#endif
    using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100cddb4u>;
    auto* actor = dynamicCast<EnemyTypeNode>(rawPtr(self->mActor), 0xe8u);
    if (actor != nullptr) {
        botw::GuestLocal<FixedSafeString32> key;
        key->mStringTop = key->mBuffer;
        key->mVtable = 0x10263950u;
        key->mBufferSize = 0x20;
        botw::abi::call<void>(0x030b0fbcu, key.ptr());
        key->mBuffer[0] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
        key->mVtable = 0x100cdcecu;

        for (s32 i = 0; i < static_cast<s32>(*rawPtr(self->mIronBallNum_s)); ++i) {
            self->mIronBallKeyName_s.callAssureTermination();
            botw::abi::call<void>(0x030b0e10u, key.ptr(), rodataStr<0x100cddc8u>(""),
                                  self->mIronBallKeyName_s.cstr(), i);
            botw::abi::call<void>(0x03126cb0u, reinterpret_cast<u8*>(actor) + 0xbf0u, key.ptr());
        }
    }

    if (u8* buf = rawPtr(self->mBufferData)) {
        s32 count = static_cast<s32>(self->mBufferCount);
        for (s32 i = 0; i < count; ++i) {
            u8* elem = buf + static_cast<u32>(i) * 0x5cu;
            virtualCall<void>(elem, 0x0cu, 0u, 2u);
            count = static_cast<s32>(self->mBufferCount);
            buf = rawPtr(self->mBufferData);
        }
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, rawPtr(botw::global_at<gptr<u8>, 0x1046c8b0u>()),
                                   rawPtr(self->mBufferData));
        virtualCall<void>(heap, 0x0cu, 6u, rawPtr(self->mBufferData));
        self->mBufferCount = 0;
        self->mBufferData = nullptr;
    }

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

void AssassinBossFirstBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mIronBallKeyName_s, "IronBallKeyName");
    getStaticParam(&mGuardAngle_s, "GuardAngle");
    getStaticParam(&mAttackInterseptDist_s, "AttackInterseptDist");
}

bool AssassinBossFirstBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b424u, 0x1048b420u, 0x100cdd84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100cdd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cdd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cdcacu>>(type);
}

BOTW_EXPORT(0x024eda20, &AssassinBossFirstBattle::destroy);
BOTW_EXPORT(0x024ee420, &AssassinBossFirstBattle::loadParams_);

BOTW_EXPORT(0x024eeadc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024eec04, &AssassinBossFirstBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
