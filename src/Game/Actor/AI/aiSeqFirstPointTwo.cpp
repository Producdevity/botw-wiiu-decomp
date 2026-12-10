#include "Game/Actor/AI/aiSeqFirstPointTwo.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void SeqFirstPointTwo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto copyF32 = [](f32 v) { return static_cast<f32>(static_cast<f64>(v)); };
    mSavedTargetPos.x = copyF32(mTargetPos_d->x);
    mSavedTargetPos.y = copyF32(mTargetPos_d->y);
    mSavedTargetPos.z = copyF32(mTargetPos_d->z);

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02890740u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1014f5a0u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), &mSavedTargetPos, key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x1014f5acu>("先行動"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028907dcu, 0u, 0u);
}

bool SeqFirstPointTwo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d928u, 0x1048d92cu, 0x1014f590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f570u>>(type);
}

BOTW_EXPORT(0x028902a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028902fc, &SeqFirstPointTwo::enter_);
BOTW_EXPORT(0x02890a28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02890a64, &aiPostLeave);
BOTW_EXPORT(0x02890a70, &SeqFirstPointTwo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
