// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTornadoMove.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorMtxView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody;
    BOTW_PAD(0xf8, 0x100);
    be<f32> mMtx[3][4];
};
BOTW_CHECK_OFFSET(ActorMtxView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ActorMtxView, mMtx, 0x1f8);

} // namespace

bool TornadoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad00u, 0x1048acfcu, 0x100b3358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3338u>>(type);
}

bool TornadoMove::init_(sead::Heap* heap) { return true; }

void TornadoMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* actor = reinterpret_cast<const ActorMtxView*>(detail::ptrOf(mActor));
    const f32 k336c = detail::readGlobal<f32>(0x100b336cu);
    const f32 del_t = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mDeleteTimer_s)));
    const f32 k3368 = detail::readGlobal<f32>(0x100b3368u);
    mDeleteTimerB = del_t;
    mTimer64 = k336c;
    mDeleteTimerA = del_t;
    const f32 hit_t = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mIgnoreHitFrame_s)));
    mSpeedX = k3368;
    mHitTimerB = hit_t;
    mTimer52 = k336c;
    mHitTimerA = hit_t;
    mSpeedZ = detail::readGlobal<f32>(0x100b3370u);
    mSpeedY = k3368;
    mAmplitude = static_cast<f32>(static_cast<f64>(static_cast<f32>(*mMinAmplitude_s)));

    be<f32> mtx[3][4];
    std::memcpy(mtx, actor->mMtx, sizeof(mtx));
    mOriginPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[1][3])));
    mOriginPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[0][3])));
    mOriginPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[2][3])));
    std::memcpy(&mRotMtx[0][0], &mtx[0][0], sizeof(be<f32>) * 2);
    std::memcpy(&mRotMtx[1][0], &mtx[1][0], sizeof(be<f32>) * 2);
    std::memcpy(&mRotMtx[2][0], &mtx[2][0], sizeof(be<f32>) * 2);
    mRotMtx[0][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[0][2])));
    mRotMtx[1][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[1][2])));
    mRotMtx[2][2] = static_cast<f32>(static_cast<f64>(static_cast<f32>(mtx[2][2])));

    if (auto* body = detail::ptrOf(actor->mBody))
        botw::abi::call<void>(0x0348cfa4u, body, k3368);
}

void TornadoMove::loadParams_() {
    getStaticParam(&mMaxAmplitude_s, "MaxAmplitude");
    getStaticParam(&mMinAmplitude_s, "MinAmplitude");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mAmplitudeAddRate_s, "AmplitudeAddRate");
    getStaticParam(&mDeleteTimer_s, "DeleteTimer");
    getStaticParam(&mFrequency_s, "Frequency");
    getStaticParam(&mIgnoreHitFrame_s, "IgnoreHitFrame");
}

void TornadoMove::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x84);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x03485c18u, val_1);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x84);
    botw::abi::call<void>(0x03485f68u, val_3);
    detail::writeField<u32>(this, 0x84, static_cast<u32>(0u));
}

BOTW_EXPORT(0x0242dce4, &TornadoMove::leave_);
BOTW_EXPORT(0x0242df48, &TornadoMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242d55c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242d5b0, &TornadoMove::init_);
BOTW_EXPORT(0x0242d5b8, &TornadoMove::enter_);
BOTW_EXPORT(0x0242dd34, &TornadoMove::loadParams_);

} // namespace uking::action
