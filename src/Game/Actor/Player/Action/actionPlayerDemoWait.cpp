// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoWait.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PlayerDemoWaitActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x8dc - 0x398);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x1238 - 0x8e8);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x1ae4 - 0x1244);
    be<u32> mField1ae4{};
    be<u32> mField1ae8{};
};
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mField1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mField1ae8, 0x1ae8);

} // namespace

void PlayerDemoWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 prevState = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 1u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x200u;
    p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x40u;
    if (prevState != 0) {
        p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x400u;
    }
    if (botw::abi::call<u32>(0x02d33884u, p) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca18u), 1u, -1.0f);
    } else if (detail::vcallAt<u32>(p, 0xe8, 0x58c) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca0cu), 1u, -1.0f);
    } else if (detail::vcallAt<u32>(p, 0xe8, 0x5e4) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca28u), 0u, -1.0f);
    } else {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca34u), 0u, -1.0f);
    }
    detail::setFinished(this);
}

void PlayerDemoWait::calc_() {
    const u32 zero_bits = detail::readGlobal<u32>(0x101cca40u);
    auto* p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
    p->mField1ae4 = zero_bits;
    p->mField1ae8 = zero_bits;

    const u32 has_state = botw::abi::call<u32>(0x02d82148u, p);
    const f32 blend_val = detail::readGlobal<f32>(0x101cca08u);

    if (has_state != 0u) {
        p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
        const auto* as_name = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(p->mSub394), 0u, 0u);
        if (as_name->isEqual(sead::SafeString::fromGuestAddr(0x101cca48u))) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cca50u), 1u, blend_val);
        } else {
            p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
            const auto* as_name2 = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::ptrOf(p->mSub394), 0u, 0u);
            if (as_name2->isEqual(sead::SafeString::fromGuestAddr(0x101cca50u))) {
                p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
                if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(p->mSub394), 0u, 0u) != 0u) {
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101cca58u), 1u, blend_val);
                }
            }
        }
    } else {
        p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
        const auto* as_name = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(p->mSub394), 0u, 0u);
        if (as_name->isEqual(sead::SafeString::fromGuestAddr(0x101cca58u))) {
            p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
            const f32 offset_y = detail::readGlobal<f32>(0x101cca44u);
            botw::GuestLocal<sead::Vector3f> top;
            std::memcpy(&top->x, &p->mPos1238.x, sizeof(be<u32>));
            top->y = static_cast<f32>(p->mPos1238.y) + offset_y;
            std::memcpy(&top->z, &p->mPos1238.z, sizeof(be<u32>));

            botw::GuestLocal<sead::Vector3f> bottom;
            std::memcpy(&bottom->x, &p->mPos1238.x, sizeof(be<u32>));
            bottom->y = static_cast<f32>(p->mPos1238.y) - offset_y;
            std::memcpy(&bottom->z, &p->mPos1238.z, sizeof(be<u32>));

            if (botw::abi::call<u32>(0x02d85374u, p, top.ptr(), bottom.ptr(), 0u, 0u) == 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101cca48u), 1u, blend_val);
            }
        }
    }

    p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
    const auto* as_name3 =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 0u, 0u);
    if (as_name3->isEqual(sead::SafeString::fromGuestAddr(0x101cca64u))) {
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4) == 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cca58u), 1u, blend_val);
        }
    }
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerDemoWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fec4u, 0x10490f68u, 0x101cc9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc9b8u>>(type);
}

BOTW_EXPORT(0x02c7de38, &PlayerDemoWait::enter_);
BOTW_EXPORT(0x02c7dfc0, &PlayerDemoWait::calc_);
BOTW_EXPORT(0x02c7e6c4, &PlayerDemoWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7e804, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7ddd4, &constructActionWithPad<PlayerDemoWait, 0x101cca7cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
