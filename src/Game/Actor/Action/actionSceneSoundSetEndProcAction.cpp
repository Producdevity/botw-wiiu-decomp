#include "Game/Actor/Action/actionSceneSoundSetEndProcAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SoundEndProcInnerView {
    BOTW_PAD(0x00, 0x4f4);
    be<u8> mSkipAll{};
};
BOTW_CHECK_OFFSET(SoundEndProcInnerView, mSkipAll, 0x4f4);

struct SoundMgrView {
    BOTW_PAD(0x00, 0x4c);
    gptr<SoundEndProcInnerView> mInner{};
};
BOTW_CHECK_OFFSET(SoundMgrView, mInner, 0x4c);

} // namespace

bool SceneSoundSetEndProcAction::oneShot_() {
    detail::vcallAt<void>(&mCtrlType_d, 0x04, 0x1c);
    detail::vcallAt<void>(&mCtrlType_d, 0x04, 0x1c);
    const char* lhs = mCtrlType_d.cstr();
    const char* rhs = reinterpret_cast<const char*>(detail::globalPtr(0x102d2f48u));
    if (lhs != rhs) {
        const char* p = lhs;
        const char* q = rhs;
        bool equal = false;
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = static_cast<u8>(*p++);
            const u8 b = static_cast<u8>(*q++);
            if (a != b)
                break;
            if (a == 0) {
                equal = true;
                break;
            }
        }
        if (!equal)
            return false;
    }
    auto* mgr = reinterpret_cast<SoundMgrView*>(detail::readGlobalPtr(0x1047c390u));
    detail::ptrOf(mgr->mInner)->mSkipAll = 1;
    return true;
}

bool SceneSoundSetEndProcAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900f8u, 0x10494088u, 0x102d2f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2f18u>>(type);
}

void SceneSoundSetEndProcAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x03508c34, &SceneSoundSetEndProcAction::oneShot_);
BOTW_EXPORT(0x03508d44, &SceneSoundSetEndProcAction::loadParams_);
BOTW_EXPORT(0x03508be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03509188, &SceneSoundSetEndProcAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
