#include "Game/Actor/AI/aiPrevASSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct PrevASSelectActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsCtrl{};
};
BOTW_CHECK_OFFSET(PrevASSelectActorView, mAsCtrl, 0x394);

bool stringsEqualBounded(const char* a, const char* b) {
    if (a == b)
        return true;
    for (u32 i = 0; i < 0x80001u; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == '\0')
            return true;
    }
    return false;
}

} // namespace

void PrevASSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = reinterpret_cast<PrevASSelectActorView*>(rawPtr(mActor));
    auto* prevName = botw::abi::call<sead::SafeString*>(0x0370e458u, rawPtr(actor->mAsCtrl), 0, 0);
    virtualCall<void>(prevName, 0x04u, 2);
    virtualCall<void>(prevName, 0x04u, 2);
    const char* prevStr = prevName->cstr();
    virtualCall<void>(&mASName_s, 0x04u, 2);
    const char* targetStr = mASName_s.cstr();

    if (prevStr == targetStr || stringsEqualBounded(prevName->cstr(), targetStr))
        aiChangeChildRaw(this, rodataStr<0x10137ba0u>("Match"), params);
    else
        aiChangeChildRaw(this, rodataStr<0x10137ba8u>("NoMatch"), params);
}

bool PrevASSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d070u, 0x1048d074u, 0x10137b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137b70u>>(type);
}

bool PrevASSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PrevASSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027ebacc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ebb28, &PrevASSelect::enter_);
BOTW_EXPORT(0x027ebcf0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ebd2c, &aiPostLeave);
BOTW_EXPORT(0x027ebd38, &PrevASSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ebdf4, &PrevASSelect::isFinished);
BOTW_EXPORT(0x027ebe30, &PrevASSelect::isFailed);

} // namespace uking::ai
