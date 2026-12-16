#include "Game/Actor/AI/aiOctarockRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10134790u>;

struct OctarockActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(OctarockActorView, flags364, 0x364);

struct TargetActorView {
    BOTW_PAD(0x0, 0x54);
    be<u8> state54;
};
BOTW_CHECK_OFFSET(TargetActorView, state54, 0x54);

} // namespace

void OctarockRoot::calc_() {
    botw::abi::call<void>(0x025e75c4u, this);
    auto* saved_actor = rawPtr(mActor);
    botw::abi::call<void>(0x027dbe98u, this);
    botw::abi::call<void>(0x027dc384u, this);

    auto* cur_actor = reinterpret_cast<OctarockActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(cur_actor->flags364) & 1u) == 0u) {
        void* raw_target = botw::abi::call<void*>(0x0378af4cu, saved_actor);
        auto* target =
            reinterpret_cast<TargetActorView*>(dynamicCast<ActorTypeNode>(raw_target, 0xe8u));
        if (target != nullptr) {
            if (static_cast<u8>(target->state54) == 2u) {
                if (botw::abi::call<u32>(0x02951ac0u, target) != 0u) {
                    botw::abi::call<void>(0x027dc44cu, this, target);
                    botw::abi::call<void>(0x02b444e4u, &mSub1ec);
                }
            } else if (static_cast<u8>(*rawPtr(mFlag130)) != 0u) {
                virtualCall<void>(target, 0xe8u, 127);
                if (botw::abi::call<u32>(0x02c19808u, target) != 0u) {
                    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101348e4u>("Suck"));
                    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
                        botw::abi::call<void>(0x0378b19cu, saved_actor, 0u);
                        botw::abi::call<void>(0x02b44578u, &mSub1ec, 0u);
                    }
                }
            }
        }
    }

    void* child = virtualCall<void*>(this, 0x0cu, 25);
    if (virtualCall<u32>(child, 0x0cu, 4) != 0u || virtualCall<u32>(child, 0x0cu, 3) != 0u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101348ecu>("Damage"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            botw::abi::call<void>(0x027dc598u, this);
        }
    }
    botw::abi::call<void>(0x0295bbc0u, this);
}

void OctarockRoot::leave_() {
    struct OctarockLinkData {
        gptr<void> mBase{};
        be<s32> mIndex{};
        u8 mFlag8{};
    };
    BOTW_CHECK_OFFSET(OctarockLinkData, mBase, 0x0);
    BOTW_CHECK_OFFSET(OctarockLinkData, mIndex, 0x4);
    BOTW_CHECK_OFFSET(OctarockLinkData, mFlag8, 0x8);

    struct OctarockActorRefLocal {
        u8 mFlag0{};
        u8 mPad1[3]{};
        be<u32> mVal4{};
        u8 mFlag8{};
        u8 mPad9[3]{};
    };
    BOTW_CHECK_SIZE(OctarockActorRefLocal, 0xc);

    for (u32 i = 0; i < 3u; ++i) {
        auto& entry = mEntries18C[i];
        if (static_cast<u32>(entry.mVal0) != 0u || entry.mFlag4 != 0u)
            botw::abi::call<void>(0x0378c734u, &entry);
    }

    if (void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 100u)) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10134900u>(""));
        auto* link = botw::abi::call<OctarockLinkData*>(0x031271f0u, sub, key.ptr());
        if (botw::abi::call<bool>(0x0378da88u, link)) {
            botw::GuestLocal<OctarockActorRefLocal> ref;
            ref->mFlag8 = 0u;
            ref->mVal4 = 0u;
            ref->mFlag0 = 0u;
            if (static_cast<s32>(link->mIndex) != -1) {
                void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                      static_cast<s32>(link->mIndex), link->mFlag8);
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (mgr != nullptr)
                    botw::abi::call<void>(0x030bb69cu, mgr);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    botw::abi::call<void>(0x0295bbc4u, this);
}

BOTW_EXPORT(0x027dc600, &OctarockRoot::calc_);
BOTW_EXPORT(0x027dc82c, &OctarockRoot::leave_);
BOTW_EXPORT(0x027dd420, &aiHandlePendingChildChange);

} // namespace uking::ai
