// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012f7f8u>;

struct NamedActorView {
    u8 pad0[4];
    sead::SafeString name;
};
BOTW_CHECK_OFFSET(NamedActorView, name, 0x4);

} // namespace

bool NPCMove::init_(sead::Heap* heap) {
    (void)heap;
    mNpc = dynamicCast<NpcTypeNode>(rawPtr(mActor), 0xe8u);

    auto* actor = reinterpret_cast<NamedActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> special(rodataStr<0x1012f844u>("Npc_Special"));
    virtualCall<void>(&actor->name, 0x4u, 2);
    virtualCall<void>(&actor->name, 0x4u, 2);
    const char* a = actor->name.cstr();
    virtualCall<void>(special.ptr(), 0x4u, 2);
    const char* b = special->cstr();

    bool equal = (a == b);
    if (!equal) {
        const char* p1 = actor->name.cstr();
        const char* p2 = special->cstr();
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(p1[i]);
            const u8 c2 = static_cast<u8>(p2[i]);
            if (c1 != c2)
                break;
            if (c1 == 0u) {
                equal = true;
                break;
            }
        }
    }
    if (equal)
        mIsSpecialNpc = 1u;
    return true;
}

bool NPCMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce74u, 0x1048ce70u, 0x1012f780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f6f8u>>(type);
}

void NPCMove::loadParams_() {
    getStaticParam(&mTerritoryRange_s, "TerritoryRange");
    getStaticParam(&mDestination_s, "Destination");
    getStaticParam(&mMoveEndASName_s, "MoveEndASName");
}

BOTW_EXPORT(0x027a71e8, &NPCMove::init_);
BOTW_EXPORT(0x027b0910, &NPCMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b00a4, &NPCMove::loadParams_);

} // namespace uking::ai
