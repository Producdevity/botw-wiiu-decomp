#include "Game/Actor/AI/aiPrevASEndSeq.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct PrevASActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsCtrl{};
};
BOTW_CHECK_OFFSET(PrevASActorView, mAsCtrl, 0x394);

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

void PrevASEndSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = reinterpret_cast<PrevASActorView*>(rawPtr(mActor));
    auto* prevName = botw::abi::call<sead::SafeString*>(0x0370e458u, rawPtr(actor->mAsCtrl), 0, 0);
    virtualCall<void>(prevName, 0x04u, 2);
    virtualCall<void>(prevName, 0x04u, 2);
    const char* prevStr = prevName->cstr();
    virtualCall<void>(&mASName_s, 0x04u, 2);
    const char* targetStr = mASName_s.cstr();

    if (prevStr == targetStr || stringsEqualBounded(prevName->cstr(), targetStr))
        aiChangeChildRaw(this, rodataStr<0x101378c8u>("End"), params);
    else
        aiChangeChildRaw(this, rodataStr<0x101378d0u>("Action"), params);
}

bool PrevASEndSeq::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d060u, 0x1048d064u, 0x101378b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101378a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137898u>>(type);
}

BOTW_EXPORT(0x027eaef8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027eaf54, &PrevASEndSeq::enter_);
BOTW_EXPORT(0x027eb254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027eb290, &aiPostLeave);
BOTW_EXPORT(0x027eb29c, &PrevASEndSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
