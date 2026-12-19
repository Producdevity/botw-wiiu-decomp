// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossIronBall.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initActorMsgSlot(void* base, s32 offset, u32 actor_addr, u32 msg_id, u32 vtable) {
    void* slot = detail::addOffset(base, offset);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, msg_id);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0xc, vtable);
}

} // namespace

PriestBossIronBall* PriestBossIronBall::construct(PriestBossIronBall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossIronBall*>(detail::allocObject(0x54cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1013f8ecu);

    for (s32 off = 0x20; off < 0x3c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x50, 0u);
    detail::writeField<u8>(self, 0x51, 0u);
    detail::writeField<u8>(self, 0x52, 0u);
    detail::writeField<u8>(self, 0x53, 0u);

    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x54), 0x2e0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x54), 8u, 0x5cu, 0x028272d8u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x334), 8u, 0x34u, 0x02827424u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initActorMsgSlot(self, 0x4d4, actor_addr, 0x08000008u, 0x1013f6a8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x4e4));
    detail::writeField<u32>(self, 0x4f0, 0u);
    detail::writeField<u32>(self, 0x4f4, 0u);
    detail::writeField<u32>(self, 0x4f8, 0u);

    initActorMsgSlot(self, 0x4fc, actor_addr, 0x080000dau, 0x1013f668u);
    detail::writeField<u32>(self, 0x50c, 0u);
    detail::writeField<u32>(self, 0x51c, 0u);
    detail::writeField<u32>(self, 0x520, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x524));

    initActorMsgSlot(self, 0x530, actor_addr, 0x080000deu, 0x1013f6c0u);
    detail::writeField<u32>(self, 0x540, 0u);
    detail::writeField<u32>(self, 0x544, 1u);
    detail::writeField<u32>(self, 0x548, 0xffffffffu);
    return self;
}

void PriestBossIronBall::loadParams_() {
    getStaticParam(&mIronBallWaitThunderTime_s, "IronBallWaitThunderTime");
    getStaticParam(&mChangeEndAnime_s, "ChangeEndAnime");
    getStaticParam(&mIronBallOffsetY_s, "IronBallOffsetY");
    getStaticParam(&mIronBallRadius_s, "IronBallRadius");
    getStaticParam(&mIronBallAngle_s, "IronBallAngle");
    getStaticParam(&mIronSummonLeftBoneName_s, "IronSummonLeftBoneName");
    getStaticParam(&mIronSummonRightBoneName_s, "IronSummonRightBoneName");
    getStaticParam(&mIronBallAngleOffset_s, "IronBallAngleOffset");
    getStaticParam(&mIsAfterAttack_s, "IsAfterAttack");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossIronBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d3f8u, 0x1048d3fcu, 0x1013f630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013f620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013f610u>>(type);
}

BOTW_EXPORT(0x02824664, &PriestBossIronBall::construct);
BOTW_EXPORT(0x0282665c, &PriestBossIronBall::loadParams_);

BOTW_EXPORT(0x028271d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282721c, &PriestBossIronBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
