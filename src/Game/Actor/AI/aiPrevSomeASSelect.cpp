#include "Game/Actor/AI/aiPrevSomeASSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include <algorithm>
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PrevSomeASSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d080u, 0x1048d084u, 0x10137e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137e60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137e50u>>(type);
}

bool PrevSomeASSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PrevSomeASSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

void PrevSomeASSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetCurrentASName = 0x0370e458u;
    constexpr s32 kASList = 0x394;
    constexpr u32 kMatch = 0x10137ee8u;
    constexpr u32 kNoMatch = 0x10137ef0u;
    const auto* current_as = botw::abi::call<const sead::SafeString*>(
        kGetCurrentASName, detail::readPtr(detail::ptrOf(mActor), kASList),
        static_cast<s32>(*mTargetBone_s), static_cast<s32>(*mSeqBank_s));
    const bool is_match =
        std::any_of(mASNames_s.begin(), mASNames_s.end(),
                    [&](const sead::SafeString& name) { return name.isEqual(*current_as); });
    botw::abi::call<void>(kAiChangeChildByName, this,
                          detail::globalPtr<const char>(is_match ? kMatch : kNoMatch), params);
}

BOTW_EXPORT(0x027ec9bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ec9f8, &aiPostLeave);
BOTW_EXPORT(0x027eca04, &PrevSomeASSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ecac0, &PrevSomeASSelect::isFinished);
BOTW_EXPORT(0x027ecafc, &PrevSomeASSelect::isFailed);
BOTW_EXPORT(0x027ec464, &PrevSomeASSelect::enter_);

} // namespace uking::ai
