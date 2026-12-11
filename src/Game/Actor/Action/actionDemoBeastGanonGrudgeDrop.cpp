// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoBeastGanonGrudgeDrop.h"

#include "Game/Actor/Action/actionCommon.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct GrudgeActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mMtxColX{};
    BOTW_PAD(0x208, 0xc);
    be<f32> mMtxColY{};
    BOTW_PAD(0x218, 0xc);
    be<f32> mMtxColZ{};
};
BOTW_CHECK_OFFSET(GrudgeActorView, mMtxColX, 0x204);
BOTW_CHECK_OFFSET(GrudgeActorView, mMtxColY, 0x214);
BOTW_CHECK_OFFSET(GrudgeActorView, mMtxColZ, 0x224);

struct GrudgeHeapHolderView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> mHeap10{};
};
BOTW_CHECK_OFFSET(GrudgeHeapHolderView, mHeap10, 0x10);

struct GrudgeDropArgBuf {
    be<u32> mHeader{};
    u8 mBuf04[0xc4]{};
    be<u32> mVtblC8{};
};
BOTW_CHECK_SIZE(GrudgeDropArgBuf, 0xcc);

} // namespace

void DemoBeastGanonGrudgeDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallAt<void>(&mASName_d, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mASName_d.cstr(), 1u, 0u, 0u, -1.0f);
    mTimer30 = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mTimer_d)));
    auto* createMgr =
        detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1047c2b8u)));
    if (!createMgr) {
        detail::setFailed(this);
        return;
    }
    botw::GuestLocal<GrudgeDropArgBuf> arg;
    arg->mHeader = 0;
    arg->mVtblC8 = 0x1002f860u;
    botw::abi::call<void>(0x031f9818u, arg->mBuf04);
    auto* actor = reinterpret_cast<GrudgeActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColX)));
    pos->y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColY)));
    pos->z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColZ)));
    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(0x1002f880u)));
    botw::abi::call<void>(0x031f9870u, arg->mBuf04, pos.ptr(), key.ptr(), 12u, 4u);
    detail::vcallAt<void>(&mGrudeRainObject_s, 0x04, 0x1c);
    auto* heapHolder = detail::ptrOf(
        *reinterpret_cast<const gptr<GrudgeHeapHolderView>*>(detail::globalPtr(0x10463f6cu)));
    botw::abi::call<void>(0x037b5e8cu, createMgr, mGrudeRainObject_s.cstr(),
                          detail::ptrOf(heapHolder->mHeap10), mDropHandle28, arg.ptr(), 0u, 1u);
    mDone34 = 0;
}

void DemoBeastGanonGrudgeDrop::loadParams_() {
    getStaticParam(&mGrudeRainObject_s, "GrudeRainObject");
    getDynamicParam(&mTimer_d, "Timer");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mFallPoint1_d, "FallPoint1");
}

bool DemoBeastGanonGrudgeDrop::init_(sead::Heap* heap) { return true; }

void DemoBeastGanonGrudgeDrop::leave_() {}

bool DemoBeastGanonGrudgeDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487df8u, 0x10487dfcu, 0x1002f840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f820u>>(type);
}

BOTW_EXPORT(0x02154204, &DemoBeastGanonGrudgeDrop::loadParams_);

BOTW_EXPORT(0x02153dec, &DemoBeastGanonGrudgeDrop::init_);
BOTW_EXPORT(0x02153df4, &DemoBeastGanonGrudgeDrop::enter_);
BOTW_EXPORT(0x02154200, &DemoBeastGanonGrudgeDrop::leave_);
BOTW_EXPORT(0x02154c00, &DemoBeastGanonGrudgeDrop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
