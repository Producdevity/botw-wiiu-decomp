#include "Game/Actor/AI/aiTargetPosOnNavFaceSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void TargetPosOnNavFaceSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0292e190u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10168bd8u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);

    const bool on_nav =
        botw::abi::call<bool>(0x02b671f8u, rawPtr(mTargetPos_d), static_cast<f32>(*mCheckDist_s));
    const char* child = on_nav ? rodataStr<0x10168be4u>("ナビメッシュ上")
                               : rodataStr<0x10168bfcu>("ナビメッシュ外");
    aiChangeChildRaw(this, child, reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0292e22cu, 0u, 0u);
}

bool TargetPosOnNavFaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df6cu, 0x1048df70u, 0x10168bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168ba8u>>(type);
}

bool TargetPosOnNavFaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

void TargetPosOnNavFaceSelect::loadParams_() {
    getStaticParam(&mCheckDist_s, "SearchRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetPosOnNavFaceSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0292dc14, (&constructAiZero<TargetPosOnNavFaceSelect, kAiCtor, 0x10168c44u>));
BOTW_EXPORT(0x0292dc84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292dce0, &TargetPosOnNavFaceSelect::enter_);
BOTW_EXPORT(0x0292df0c, &TargetPosOnNavFaceSelect::loadParams_);
BOTW_EXPORT(0x0292e5ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292e5e8, &aiPostLeave);
BOTW_EXPORT(0x0292e5f4, &TargetPosOnNavFaceSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292e6b0, &TargetPosOnNavFaceSelect::isFinished);
BOTW_EXPORT(0x0292e6ec, &TargetPosOnNavFaceSelect::isFailed);

} // namespace uking::ai
