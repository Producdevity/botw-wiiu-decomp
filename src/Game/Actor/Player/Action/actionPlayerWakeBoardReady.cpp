// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardReady.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct WakeBoardLinkView {
    gptr<void> mLink{};
    be<s32> mId{};
    be<u8> mFlag{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_OFFSET(WakeBoardLinkView, mLink, 0x00);
BOTW_CHECK_OFFSET(WakeBoardLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(WakeBoardLinkView, mFlag, 0x08);

struct WakeBoardHandleView {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 3);
    be<u32> mVal4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(WakeBoardHandleView, 0x0c);

struct WakeBoardSub70View {
    BOTW_PAD(0x00, 0x04);
    gptr<void> mOwner{};
};
BOTW_CHECK_OFFSET(WakeBoardSub70View, mOwner, 0x04);

struct WakeBoardSub1328View {
    BOTW_PAD(0x00, 0x70);
    gptr<WakeBoardSub70View> mSub70{};
};
BOTW_CHECK_OFFSET(WakeBoardSub1328View, mSub70, 0x70);

struct WakeBoardActorView {
    BOTW_PAD(0x00, 0x12a8);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    BOTW_PAD(0x12aa, 0x7e);
    gptr<WakeBoardSub1328View> mSub1328{};
    BOTW_PAD(0x132c, 0x7b8);
    be<f32> mTimer1ae4{};
    be<f32> mTimer1ae8{};
    BOTW_PAD(0x1aec, 0x86c);
    WakeBoardLinkView mLink2358{};
};
BOTW_CHECK_OFFSET(WakeBoardActorView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(WakeBoardActorView, mFlag12a9, 0x12a9);
BOTW_CHECK_OFFSET(WakeBoardActorView, mSub1328, 0x1328);
BOTW_CHECK_OFFSET(WakeBoardActorView, mTimer1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(WakeBoardActorView, mTimer1ae8, 0x1ae8);
BOTW_CHECK_OFFSET(WakeBoardActorView, mLink2358, 0x2358);

} // namespace

void PlayerWakeBoardReady::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dcce8u), -1.0f,
                          1u);
    if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) == 0) {
        botw::GuestLocal<WakeBoardHandleView> handle;
        handle->mFlag0 = 0;
        handle->mVal4 = 0;
        handle->mFlag8 = 0;
        auto* p = reinterpret_cast<WakeBoardActorView*>(detail::ptrOf(mActor));
        auto* link = &p->mLink2358;
        if (static_cast<s32>(link->mId) == -1) {
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
        } else {
            auto* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mLink));
            auto* proc =
                botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mLink),
                                       static_cast<u32>(link->mId), static_cast<u8>(link->mFlag));
            if (proc) {
                void* target = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101dcc60u>(
                    reinterpret_cast<ksys::act::Actor*>(proc));
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), target);
            }
            if (lock) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
        }
        botw::abi::call<void>(0x030e5958u, handle.ptr(), detail::ptrOf(mActor), 0u);
        auto* p2 = reinterpret_cast<WakeBoardActorView*>(detail::ptrOf(mActor));
        detail::ptrOf(detail::ptrOf(p2->mSub1328)->mSub70)->mOwner = p2;
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    }
    auto* p3 = reinterpret_cast<WakeBoardActorView*>(detail::ptrOf(mActor));
    p3->mFlag12a8 = static_cast<u8>(botw::abi::call<u32>(0x02cf4c50u, this));
    auto* p4 = reinterpret_cast<WakeBoardActorView*>(detail::ptrOf(mActor));
    p4->mFlag12a9 = 0;
    auto* p5 = reinterpret_cast<WakeBoardActorView*>(detail::ptrOf(mActor));
    p5->mTimer1ae4 = 0.0f;
    p5->mTimer1ae8 = 0.0f;
}

void PlayerWakeBoardReady::loadParams_() {
    getDynamicParam(&mCreateSelf_d, "CreateSelf");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool PlayerWakeBoardReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b4u, 0x10491158u, 0x101dcc90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dcc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcc50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcc40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcc30u>>(type);
}

bool PlayerWakeBoardReady::isChangeable() const { return false; }

void PlayerWakeBoardReady::leave_() {}

BOTW_EXPORT(0x02cf54bc, &PlayerWakeBoardReady::enter_);
BOTW_EXPORT(0x02cf57d8, &PlayerWakeBoardReady::loadParams_);

BOTW_EXPORT(0x02cf6100, &PlayerWakeBoardReady::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf629c, &PlayerWakeBoardReady::isChangeable);
BOTW_EXPORT(0x02cf62a4, &PlayerWakeBoardReady::leave_);

} // namespace uking::action
