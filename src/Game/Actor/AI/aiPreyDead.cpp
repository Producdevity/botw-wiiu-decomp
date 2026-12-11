// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPreyDead.h"

namespace uking::ai {

namespace {

struct PreyDeadFlagView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(PreyDeadFlagView, mFlags, 0x100);

} // namespace

bool PreyDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d09cu, 0x1048d098u, 0x1013825cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013824cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013823cu>>(type);
}

bool PreyDead::init_(sead::Heap* heap) { return true; }

void PreyDead::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct PosMatrixView {
        BOTW_PAD(0x00, 0x7c);
        be<f32> mX{};
        BOTW_PAD(0x80, 0xc);
        be<f32> mY{};
        BOTW_PAD(0x90, 0xc);
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(PosMatrixView, mX, 0x7c);
    BOTW_CHECK_OFFSET(PosMatrixView, mY, 0x8c);
    BOTW_CHECK_OFFSET(PosMatrixView, mZ, 0x9c);
    struct InlineParamPackBuf {
        u8 mEntries[52 * 32]{};
        be<s32> mCount{};
    };
    BOTW_CHECK_SIZE(InlineParamPackBuf, 0x684);

    botw::abi::call<void>(0x02b62e04u, rawPtr(mActor));
    if (auto* mat = botw::abi::call<const PosMatrixView*>(0x037966a8u, rawPtr(mActor))) {
        mSavedPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mX)));
        mSavedPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mY)));
        mSavedPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mZ)));
    }
    botw::abi::call<void>(0x0339bd70u, rawPtr(mActor));
    if (auto* flag_obj = virtualCall<PreyDeadFlagView*>(rawPtr(mActor), 0xe8u, 130u))
        flag_obj->mFlags = 0x200u;
    auto* flags = &actorView(rawPtr(mActor))->mActorFlags2;
    *flags = static_cast<u32>(*flags) | 0x04000000u;
    mField68 = -1.0f;
    mField64 = -1.0f;
    mField60 = -1.0f;

    botw::GuestLocal<InlineParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027edfa8u);
    pack->mCount = 0;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101382f0u>("IsIgnoreSame"));
    botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x101382e4u>("倒れ中"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027ee044u, 0u, 0u);
}

void PreyDead::leave_() {
    if (void* pos = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
        botw::abi::call<void>(0x0344ba78u, pos, &mSavedPos);
    if (auto* flag_obj = virtualCall<PreyDeadFlagView*>(rawPtr(mActor), 0xe8u, 130u))
        flag_obj->mFlags = static_cast<u32>(flag_obj->mFlags) & ~0x200u;
}

void PreyDead::loadParams_() {
    getStaticParam(&mSendRadius_s, "SendRadius");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
}

BOTW_EXPORT(0x027ee150, &PreyDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ed638, &PreyDead::init_);
BOTW_EXPORT(0x027ed640, &PreyDead::enter_);
BOTW_EXPORT(0x027edc5c, &PreyDead::leave_);
BOTW_EXPORT(0x027edd0c, &PreyDead::loadParams_);

} // namespace uking::ai
