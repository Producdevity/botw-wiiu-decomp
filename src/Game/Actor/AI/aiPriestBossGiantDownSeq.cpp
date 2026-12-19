// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantDownSeq.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initVec2WithState(void* base, s32 offset, u32 fill_val) {
    detail::writeField<u32>(base, offset, fill_val);
    detail::writeField<u32>(base, offset + 4, fill_val);
    detail::writeField<u32>(base, offset + 8, 0u);
    detail::writeField<u8>(base, offset + 12, 0u);
    detail::writeField<u32>(base, offset + 16, 0u);
}

} // namespace

PriestBossGiantDownSeq* PriestBossGiantDownSeq::construct(PriestBossGiantDownSeq* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossGiantDownSeq*>(detail::allocObject(0xb0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1013e600u);

    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);

    for (s32 off = 0x34; off < 0x44; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 fill = detail::readGlobal<u32>(0x1013e534u);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);

    detail::writeField<u32>(self, 0x44, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x48, 0x080000d7u);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeGuestPtr(self, 0x50, 0x1013e50cu);
    initVec2WithState(self, 0x54, fill);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x68));
    detail::writeField<u32>(self, 0x74, 0xffffffffu);
    detail::writeField<u32>(self, 0x78, 0xffffffffu);
    detail::writeField<u32>(self, 0x7c, 0u);
    detail::writeField<u32>(self, 0x80, 0u);
    detail::writeField<u8>(self, 0x84, 0u);
    detail::writeGuestPtr(self, 0x88, 0x101ad5b8u);
    initVec2WithState(self, 0x8c, fill);

    detail::writeField<u32>(self, 0xa0, fill);
    detail::writeField<u32>(self, 0xa4, fill);
    detail::writeField<u32>(self, 0xa8, fill);
    detail::writeField<u8>(self, 0xac, 0u);
    detail::writeField<u8>(self, 0xad, 0u);
    return self;
}

void PriestBossGiantDownSeq::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mRecoverIfAlreadyDown_s, "RecoverIfAlreadyDown");
    getStaticParam(&mIsUseRecover_s, "IsUseRecover");
    getStaticParam(&mHitGroundASName_s, "HitGroundASName");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

bool PriestBossGiantDownSeq::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossGiantDownSeq::handleAck_(const ksys::MessageAck& ack) {
    if (botw::abi::call<u32>(0x02b38decu, mSub44, &ack) == 0u)
        return false;
    mAckFlagAd = 1u;
    return true;
}

bool PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d368u, 0x1048d36cu, 0x1013e524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013e4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013e4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013e4a4u>>(type);
}

BOTW_EXPORT(0x0281d3b8, &PriestBossGiantDownSeq::construct);
BOTW_EXPORT(0x0281de88, &PriestBossGiantDownSeq::loadParams_);

BOTW_EXPORT(0x0281d890, &PriestBossGiantDownSeq::init_);
BOTW_EXPORT(0x0281dff4, &PriestBossGiantDownSeq::handleAck_);
BOTW_EXPORT(0x0281e0cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281e120, &PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
