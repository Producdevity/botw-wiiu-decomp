// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDlcGondolaCreateTag.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initFixedObjArray(void* base, s32 offset, u32 count) {
    void* arr = detail::addOffset(base, offset);
    for (s32 off = 0; off < 0x14; off += 4)
        detail::writeField<u32>(arr, off, 0u);
    const u32 nodes_addr = detail::guestAddrOf(detail::addOffset(arr, 0x14));
    detail::writeField<u32>(arr, 0x0c, nodes_addr);
    for (u32 i = 0; i + 1u < count; ++i) {
        const s32 cur_off = 0x14 + static_cast<s32>(i * 0xcu);
        detail::writeField<u32>(arr, cur_off, nodes_addr + (i + 1u) * 0xcu);
    }
    detail::writeField<u32>(arr, 0x14 + static_cast<s32>((count - 1u) * 0xcu), 0u);
    detail::writeField<u32>(arr, 0x10, nodes_addr);
    botw::abi::call<void>(0x0308ea24u, arr, count,
                          detail::addOffset(arr, 0x14 + static_cast<s32>(count * 0xcu)));
}

} // namespace

DgnObjDlcGondolaCreateTag* DgnObjDlcGondolaCreateTag::construct(DgnObjDlcGondolaCreateTag* self,
                                                                const InitArg* arg) {
    if (!self) {
        self = static_cast<DgnObjDlcGondolaCreateTag*>(detail::allocObject(0x6b0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1000c9d4u);

    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u32>(self, 0x1c, 0u);

    initFixedObjArray(self, 0x20, 32u);
    initFixedObjArray(self, 0x234, 64u);

    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x648), 5u, 8u, 0x0378c550u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x670));

    void* link678 = detail::addOffset(self, 0x678);
    detail::writeGuestPtr(link678, 0x20, 0x1000c8f8u);
    botw::abi::call<void>(0x0378dca0u, link678);
    detail::writeField<u32>(link678, 0x0c, 0xffffffffu);
    detail::writeField<u32>(link678, 0x10, 0xffffffffu);
    detail::writeField<u32>(link678, 0x14, 0u);
    detail::writeField<u32>(link678, 0x18, 0u);
    detail::writeField<u8>(link678, 0x1c, 0u);
    detail::writeGuestPtr(link678, 0x20, 0x1000c948u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(link678, 0x24));
    detail::writeField<u32>(link678, 0x30, 0u);

    detail::writeField<u32>(self, 0x6ac, detail::readGlobal<u32>(0x1000c968u));
    return self;
}

void DgnObjDlcGondolaCreateTag::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getMapUnitParam(&mIntervalTime_m, "IntervalTime");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

bool DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e94u, 0x10486e98u, 0x1000c918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c8c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c8b8u>>(type);
}

bool DgnObjDlcGondolaCreateTag::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x02074c58u, this);
    for (s32 i = 1; i <= 5; ++i) {
        const f32 offset = static_cast<f32>(i) * static_cast<f32>(*mIntervalTime_m);
        botw::abi::call<void>(0x02074d90u, this, &mInitialGondolas[i - 1], offset);
    }
    return true;
}

void DgnObjDlcGondolaCreateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02074c58u, this);
    botw::abi::call<void>(0x02074d90u, this, &mCurrentGondola, 0.0f);
    mSpawnTimer = *mIntervalTime_m;
}

BOTW_EXPORT(0x020748b0, &DgnObjDlcGondolaCreateTag::construct);
BOTW_EXPORT(0x02074f30, &DgnObjDlcGondolaCreateTag::init_);
BOTW_EXPORT(0x02074fd0, &DgnObjDlcGondolaCreateTag::enter_);
BOTW_EXPORT(0x0207551c, &DgnObjDlcGondolaCreateTag::loadParams_);
BOTW_EXPORT(0x02075cf0, &DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
