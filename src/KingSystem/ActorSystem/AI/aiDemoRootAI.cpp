// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

struct DemoActorEventSub {
    BOTW_PAD(0x00, 0xa8);
    gptr<void> mDemoReceiver;
};
BOTW_CHECK_OFFSET(DemoActorEventSub, mDemoReceiver, 0xa8);

struct DemoActorAiProgram {
    BOTW_PAD(0x00, 0x2fc);
    be<s32> mDemoChildrenSize;
    be<u32> mDemoChildrenPtr;
};
BOTW_CHECK_OFFSET(DemoActorAiProgram, mDemoChildrenSize, 0x2fc);

struct DemoActorController {
    BOTW_PAD(0x00, 0x74);
    gptr<DemoActorAiProgram> mAiProgram;
};
BOTW_CHECK_OFFSET(DemoActorController, mAiProgram, 0x74);

struct DemoActorView {
    BOTW_PAD(0x00, 0x390);
    gptr<DemoActorEventSub> mEventSub;
    BOTW_PAD(0x394, 0x08);
    gptr<DemoActorController> mController;
};
BOTW_CHECK_OFFSET(DemoActorView, mEventSub, 0x390);
BOTW_CHECK_OFFSET(DemoActorView, mController, 0x39c);

class DemoRootAI : public Ai {
  public:
    static constexpr u32 kResetOnEnter = 0x030ea2ccu;
    static constexpr u32 kCleanupSubActions = 0x03157724u;
    static constexpr u32 kSyncDemoActions = 0x031577a8u;
    static constexpr u32 kNotifyDemoLeave = 0x03158c04u;
    static constexpr u32 kActionHandleAck = 0x030ead44u;
    static constexpr u32 kInitChildrenImpl = 0x037b8af0u;
    static constexpr u32 kChangeChildByIdx = 0x037b7e9cu;
    static constexpr u32 kClearChild = 0x037b7cd4u;

    void enter_();
    void leave_();
    bool handleAck_(const MessageAck* ack);
    bool initChildren(const AIDefSet& def_set, sead::Heap* heap);
    void handlePendingChildChange_();
    void postLeave();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::Buffer<gptr<ActionBase>> mSubActions;
    be<u16> mState;
    be<u16> mPrevState;
};
BOTW_CHECK_OFFSET(DemoRootAI, mSubActions, 0x20);
BOTW_CHECK_OFFSET(DemoRootAI, mState, 0x28);
BOTW_CHECK_OFFSET(DemoRootAI, mPrevState, 0x2a);

void DemoRootAI::enter_() {
#if BOTW_GUEST_LAYOUT
    mState = static_cast<u16>(static_cast<u16>(mState) & 4u);
    mPrevState = 0u;
    botw::abi::call<void>(kResetOnEnter, this);
    botw::abi::call<void>(kSyncDemoActions, this);
#endif
}

void DemoRootAI::leave_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCleanupSubActions, this);
    auto* actor = reinterpret_cast<DemoActorView*>(mActor.get());
    botw::abi::call<void>(kNotifyDemoLeave, actor->mEventSub->mDemoReceiver.get(), actor);
#endif
}

bool DemoRootAI::handleAck_(const MessageAck* ack) {
#if BOTW_GUEST_LAYOUT
    if (!ack)
        return false;
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(ack));
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
    const auto* msg_type = botw::abi::call<const be<u32>*>(fn, ack);
    if (static_cast<u32>(*msg_type) == 0x0080000cu)
        return true;

    u32 cur = mSubActions.mBuffer.raw();
    const u32 end = cur + static_cast<u32>(mSubActions.size()) * sizeof(gptr<ActionBase>);
    for (; cur != end; cur += sizeof(gptr<ActionBase>)) {
        ActionBase* action = (*botw::guest_to_host<gptr<ActionBase>>(cur)).get();
        if (action && botw::abi::call<bool>(kActionHandleAck, action, ack))
            return true;
    }
    return false;
#else
    (void)ack;
    return false;
#endif
}

bool DemoRootAI::initChildren(const AIDefSet& def_set, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    (void)def_set;
    const auto* actor = reinterpret_cast<const DemoActorView*>(mActor.get());
    DemoActorAiProgram* prog = actor->mController->mAiProgram.get();
    const s32 count = prog->mDemoChildrenSize;
    if (count == 0)
        return true;
    return botw::abi::tail_call<bool>(kInitChildrenImpl, this, count, nullptr,
                                      &prog->mDemoChildrenSize, heap);
#else
    (void)def_set;
    (void)heap;
    return true;
#endif
}

void DemoRootAI::handlePendingChildChange_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(kChangeChildByIdx, this,
                               static_cast<u32>(static_cast<u16>(mPendingChildIdx)), nullptr);
#endif
}

void DemoRootAI::postLeave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(kClearChild, this, static_cast<u32>(kInvalidIdx));
#endif
}

bool DemoRootAI::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    const auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtbl_addr) -> bool {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        auto* info = botw::guest_to_host<be<u32>>(info_addr);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *info = vtbl_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10490194u, 0x1049266cu, 0x102873ecu))
        return true;
    if (check_rtti(0x10485ed8u, 0x10486e88u, 0x102873dcu))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102873ccu);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0315782c, &DemoRootAI::enter_);
BOTW_EXPORT(0x03157900, &DemoRootAI::leave_);
BOTW_EXPORT(0x03157a9c, &DemoRootAI::handleAck_);
BOTW_EXPORT(0x03157b68, &DemoRootAI::initChildren);
BOTW_EXPORT(0x031586b4, &DemoRootAI::handlePendingChildChange_);
BOTW_EXPORT(0x031586f0, &DemoRootAI::postLeave);
BOTW_EXPORT(0x031586fc, &DemoRootAI::checkDerivedRuntimeTypeInfo);

} // namespace ksys::act::ai
