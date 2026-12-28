// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokAnswerResponceRoot.h"

#include <cstring>

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

void readMatrixColumn(const props::Matrix34f* mtx, u32 col_idx, sead::Vector3f& out) {
    std::memcpy(&out.x, &mtx->m[0][col_idx], sizeof(be<f32>));
    std::memcpy(&out.y, &mtx->m[1][col_idx], sizeof(be<f32>));
    std::memcpy(&out.z, &mtx->m[2][col_idx], sizeof(be<f32>));
}

void writeMatrixColumn(props::Matrix34f& mtx, u32 col_idx, const sead::Vector3f& col) {
    std::memcpy(&mtx.m[0][col_idx], &col.x, sizeof(be<f32>));
    std::memcpy(&mtx.m[1][col_idx], &col.y, sizeof(be<f32>));
    std::memcpy(&mtx.m[2][col_idx], &col.z, sizeof(be<f32>));
}

} // namespace

void KorokAnswerResponceRoot::loadParams_() {
    getMapUnitParam(&mEffectDispSize_m, "EffectDispSize");
    getMapUnitParam(&mIsNoResponceSound_m, "IsNoResponceSound");
    getMapUnitParam(&mEffectDispActorName_m, "EffectDispActorName");
    getMapUnitParam(&mEffectDIspOffset_m, "EffectDIspOffset");
}

bool KorokAnswerResponceRoot::init_(sead::Heap* heap) { return true; }

void KorokAnswerResponceRoot::calc_() {
    if (botw::abi::call<u32>(0x0339a0d0u, rawPtr(mActor)) == 0u)
        return;

    botw::abi::call<void>(0x026e93b8u, this);

    if (mStarted == 0u) {
        if (!*mIsNoResponceSound_m) {
            botw::abi::call<void>(0x0383e980u, botw::global_ptr_at<const char, 0x10117c4cu>(),
                                  mEffectHandle.data());
        }
        if (mSoundStarted == 0u) {
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor),
                                  botw::global_ptr_at<const char, 0x10117c60u>(), 2u,
                                  mSoundHandle.data());
        }
        mStarted = 1u;
    }

    if (rawPtr(mTargetLink.actor) == nullptr)
        return;

    botw::GuestLocal<props::Matrix34f> mtx;
#if BOTW_GUEST_LAYOUT
    std::memcpy(mtx.ptr(), botw::global_ptr_at<const props::Matrix34f, 0x10549864u>(),
                sizeof(props::Matrix34f));
#else
    mtx->m[0][0] = 1.0f;
    mtx->m[1][1] = 1.0f;
    mtx->m[2][2] = 1.0f;
#endif

    botw::GuestLocal<sead::Vector3f> pos(sead::Vector3f::zero());
    readMatrixColumn(botw::abi::call<const props::Matrix34f*>(0x030e3a9cu, &mTargetLink), 3u,
                     *pos.ptr());

    sead::Vector3f col0 = sead::Vector3f::zero();
    readMatrixColumn(botw::abi::call<const props::Matrix34f*>(0x030e3a9cu, &mTargetLink), 0u, col0);
    sead::Vector3f col1 = sead::Vector3f::zero();
    readMatrixColumn(botw::abi::call<const props::Matrix34f*>(0x030e3a9cu, &mTargetLink), 1u, col1);
    sead::Vector3f col2 = sead::Vector3f::zero();
    readMatrixColumn(botw::abi::call<const props::Matrix34f*>(0x030e3a9cu, &mTargetLink), 2u, col2);

    props::normalizeVec3(col0);
    props::normalizeVec3(col1);
    props::normalizeVec3(col2);

    writeMatrixColumn(*mtx.ptr(), 0u, col0);
    writeMatrixColumn(*mtx.ptr(), 1u, col1);
    writeMatrixColumn(*mtx.ptr(), 2u, col2);

    botw::abi::call<void>(0x026e9218u, this, mtx.ptr(), pos.ptr());
}

void KorokAnswerResponceRoot::leave_() {}

bool KorokAnswerResponceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7e0u, 0x1048c7dcu, 0x10117bacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117b8cu>>(type);
}

BOTW_EXPORT(0x026e9b20, &KorokAnswerResponceRoot::loadParams_);

BOTW_EXPORT(0x026e9200, &KorokAnswerResponceRoot::init_);
BOTW_EXPORT(0x026e97a0, &KorokAnswerResponceRoot::calc_);
BOTW_EXPORT(0x026e9b1c, &KorokAnswerResponceRoot::leave_);
BOTW_EXPORT(0x026e9c74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e9cbc, &KorokAnswerResponceRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
