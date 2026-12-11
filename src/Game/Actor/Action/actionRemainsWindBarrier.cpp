// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWindBarrier.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BarrierBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount;
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mItems;
};
BOTW_CHECK_OFFSET(BarrierBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(BarrierBodyListView, mItems, 0x14);

struct BarrierParamEntryView {
    BOTW_PAD(0x00, 0x2c);
    be<u32> mField2c;
};
BOTW_CHECK_OFFSET(BarrierParamEntryView, mField2c, 0x2c);

struct BarrierParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<BarrierParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(BarrierParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(BarrierParamSubView, mEntries, 0x244);

struct BarrierParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<BarrierParamSubView> mSub;
};
BOTW_CHECK_OFFSET(BarrierParamHolderView, mSub, 0x78);

struct BarrierActorView {
    BOTW_PAD(0x00, 0x1f8);
    u8 mMtx1f8[0x30];
    BOTW_PAD(0x228, 0x174);
    gptr<BarrierParamHolderView> mParamHolder;
    gptr<void> mBodySet;
};
BOTW_CHECK_OFFSET(BarrierActorView, mMtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(BarrierActorView, mParamHolder, 0x39c);
BOTW_CHECK_OFFSET(BarrierActorView, mBodySet, 0x3a0);

} // namespace

void RemainsWindBarrier::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<BarrierActorView*>(detail::ptrOf(mActor));
    void* key1 = botw::abi::call<void*>(0x02c1960cu);
    auto* list =
        botw::abi::call<BarrierBodyListView*>(0x034bcbbcu, detail::ptrOf(actor->mBodySet), key1);
    if (list != nullptr) {
        void* body = nullptr;
        if (static_cast<s32>(list->mCount) != 0)
            body = detail::ptrOf(*detail::ptrOf(list->mItems));
        mBody10 = body;
        if (body != nullptr) {
            void* sub_actor = botw::abi::call<void*>(0x02c199c0u, actor);
            auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
            auto* entries = detail::ptrOf(sub->mEntries);
            if (static_cast<u32>(sub->mEntryCount) > 8u)
                entries += 8;
            const u32 param2c = static_cast<u32>(detail::ptrOf(*entries)->mField2c);
            const f32 val = detail::readGlobal<f32>(0x10094598u);
            botw::abi::call<void>(0x02c14f90u, sub_actor, 0x4000u, 12u, param2c, 0u, 0u, 1u, -1,
                                  val, 0u, 1u, -1);
            botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody10), actor->mMtx1f8, 1u);
            botw::abi::call<void>(0x02c19d74u, detail::ptrOf(mBody10), actor, 0u);
            botw::abi::call<void>(0x02c199ecu, detail::ptrOf(mBody10), 0u);
        }
    }

    void* key2 = botw::abi::call<void*>(0x02c19624u);
    void* body2 = botw::abi::call<void*>(0x034bcbbcu, detail::ptrOf(actor->mBodySet), key2);
    mBody14 = body2;
    if (body2 != nullptr) {
        botw::abi::call<void>(0x034a9c4cu, body2, actor->mMtx1f8);
        botw::abi::call<void>(0x034a9ae0u, detail::ptrOf(mBody14));
    }
}

bool RemainsWindBarrier::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2b0u, 0x1048a2b4u, 0x10094588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094568u>>(type);
}

BOTW_EXPORT(0x02383544, &RemainsWindBarrier::enter_);
BOTW_EXPORT(0x0238375c, &RemainsWindBarrier::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
