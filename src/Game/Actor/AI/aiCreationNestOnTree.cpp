// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCreationNestOnTree.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiItemOnTree.h"

namespace uking::ai {

bool CreationNestOnTree::init_(sead::Heap* heap) {
    if (!reinterpret_cast<ItemOnTree*>(this)->init_(heap))
        return false;
    const u32 flag = static_cast<u32>(actorView(rawPtr(mActor))->mField4fc) != 0u ? 1u : 0u;
    return botw::abi::call<u32>(0x02b3e6b8u, mSubObj74, heap, rodataStr<0x10549fecu>(""), flag) !=
           0u;
}

void CreationNestOnTree::loadParams_() {
    botw::abi::call<void>(0x026dbf40u, this); // uking::ai::ItemOnTree::loadParams_
    getStaticParam(&mActorNum_s, "ActorNum");
    getStaticParam(&mTargetEscapedRadius_s, "TargetEscapedRadius");
    getStaticParam(&mIsRemainNum_s, "IsRemainNum");
}

BOTW_EXPORT(0x0255a4fc, &CreationNestOnTree::init_);
BOTW_EXPORT(0x0255a650, &CreationNestOnTree::loadParams_);

} // namespace uking::ai
