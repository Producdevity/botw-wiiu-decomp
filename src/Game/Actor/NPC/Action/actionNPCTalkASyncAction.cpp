// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/Action/actionNPCTalkASyncAction.h"

namespace uking::action {

void NPCTalkASyncAction::loadParams_() {
    getDynamicParam(&mDispFrame_d, "DispFrame");
    getDynamicParam(&mIsChecked_d, "IsChecked");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool NPCTalkASyncAction::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

BOTW_EXPORT(0x03326190, &NPCTalkASyncAction::init_);
BOTW_EXPORT(0x03326198, &NPCTalkASyncAction::loadParams_);

} // namespace uking::action
