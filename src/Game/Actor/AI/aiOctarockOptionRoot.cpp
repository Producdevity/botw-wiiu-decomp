#include "Game/Actor/AI/aiOctarockOptionRoot.h"

#include <array>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10134308u>;
using ObjTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10134338u>;

struct Sub4View {
    be<u32> field0;
    be<u32> field4;
};
BOTW_CHECK_OFFSET(Sub4View, field4, 0x4);

struct Mgr54View {
    BOTW_PAD(0x0, 0x54);
    gptr<void> sub54;
};
BOTW_CHECK_OFFSET(Mgr54View, sub54, 0x54);

} // namespace

void enter_SimpleLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

void OctarockOptionRoot::calc_() {
    botw::abi::call<void>(0x028a4f60u, this);

    if (*rawPtr(mFlag80) != 0u) {
        void* raw_parent = botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor));
        void* parent = dynamicCast<ActorTypeNode>(raw_parent, 0xe8u);
        bool need_release = true;
        if (parent != nullptr && botw::abi::call<u32>(0x02c19788u, parent) == 0u) {
            if (botw::abi::call<u32>(0x02c19788u, rawPtr(mActor)) == 0u)
                need_release = false;
        }
        if (need_release) {
            if (virtualCall<void*>(rawPtr(mActor), 0xe8u, 134) != nullptr) {
                auto* sub = virtualCall<Sub4View*>(rawPtr(mActor), 0xe8u, 134);
                sub->field4 = 1u;
            }
            botw::abi::call<void>(0x0294ba9cu, rawPtr(mActor), 0u);
        }
    }

    if (botw::abi::call<u32>(0x02c19808u, rawPtr(mActor)) != 0u) {
        void* raw_sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126);
        if (void* obj = dynamicCast<ObjTypeNode>(raw_sub, 0x1cu)) {
            botw::GuestLocal<LocalStorage<0x10>> out_pos{};
            if (virtualCall<u32>(obj, 0x1cu, 26, out_pos.ptr()) != 0u) {
                botw::abi::call<void>(0x0359c048u, rawPtr(mActor), 13u, 1.0f);
                botw::abi::call<void>(0x0359baa8u, rawPtr(mActor), rodataStr<0x10134370u>("Effect"),
                                      0u);
                botw::GuestLocal<std::array<be<u32>, 4>> handle{};
                handle.ptr()->fill(0u);
                botw::abi::call<void>(0x0383e968u, rawPtr(mActor), rodataStr<0x10134370u>("Effect"),
                                      0u, handle.ptr());
                botw::abi::call<void>(0x0383f3d8u, handle.ptr(), out_pos.ptr());
            }
        }
    }

    if (botw::abi::call<u32>(0x027da8ecu, this) != 0u) {
        if (auto* mgr =
                reinterpret_cast<Mgr54View*>(rawPtr(botw::global_at<gptr<void>, 0x1046dd70u>()))) {
            if (void* sub54 = rawPtr(mgr->sub54)) {
                botw::abi::call<void>(0x0337516cu, sub54, rawPtr(mActor));
            }
        }
    }
}

void OctarockOptionRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_SimpleLiftable(this, params);
    if (auto* physics = rawPtr(actorView(rawPtr(mActor))->mPhysics)) {
        botw::GuestLocal<be<u32>> key0(8u);
        botw::abi::call<void>(0x034c0d48u, physics, key0.ptr());
        botw::GuestLocal<be<u32>> key1(2u);
        botw::abi::call<void>(0x034c0d48u, physics, key1.ptr());
        botw::GuestLocal<be<u32>> key2(10u);
        botw::abi::call<void>(0x034c0d48u, physics, key2.ptr());
        botw::GuestLocal<be<u32>> key3(9u);
        botw::abi::call<void>(0x034c0d48u, physics, key3.ptr());
    }
    if (*mIsResetVelocity_s != 0u) {
        botw::abi::call<void>(0x02952f04u, rawPtr(mActor), 0u, 1.0f, 5.0f);
    }
}

bool OctarockOptionRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf30u, 0x1048cf34u, 0x10134318u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x101342f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101342e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101342c8u>>(type);
}

BOTW_EXPORT(0x027da82c, &OctarockOptionRoot::enter_);
BOTW_EXPORT(0x027da9a0, &OctarockOptionRoot::calc_);
BOTW_EXPORT(0x027dade8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027dae24, &aiPostLeave);
BOTW_EXPORT(0x027dae34, &OctarockOptionRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
