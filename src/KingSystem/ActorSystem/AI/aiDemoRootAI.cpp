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
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    static constexpr u32 kFindContainHeap = 0x030a9eb8u;
    static constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    static constexpr u32 kAiCtor = 0x037b7cf0u;
    static constexpr u32 kAiDtor = 0x037b7d90u;
    static constexpr u32 kActorHasTag = 0x03394870u;
    static constexpr u32 kActionHandleMessage = 0x030eabd8u;
    static constexpr u32 kActionGetName = 0x030ea5e4u;
    static constexpr u32 kAppendFormat = 0x030b0f34u;
    static constexpr u32 kResetOnEnter = 0x030ea2ccu;
    static constexpr u32 kCleanupSubActions = 0x03157724u;
    static constexpr u32 kSyncDemoActions = 0x031577a8u;
    static constexpr u32 kNotifyDemoLeave = 0x03158c04u;
    static constexpr u32 kActionHandleAck = 0x030ead44u;
    static constexpr u32 kInitChildrenImpl = 0x037b8af0u;
    static constexpr u32 kChangeChildByIdx = 0x037b7e9cu;
    static constexpr u32 kClearChild = 0x037b7cd4u;

    static DemoRootAI* construct(DemoRootAI* self, const void* param);
    static void destroy(DemoRootAI* self, s32 flags);
    bool init_(sead::Heap* heap);
    void enter_();
    void calc_();
    void leave_();
    bool handleMessage_(const void* msg);
    bool handleAck_(const MessageAck* ack);
    bool initChildren(const AIDefSet& def_set, sead::Heap* heap);
    void getCurrentName(sead::BufferedSafeString* out, const ActionBase* stop_at) const;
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

DemoRootAI* DemoRootAI::construct(DemoRootAI* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DemoRootAI*>(kOperatorNew, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, param);
    self->mVtable = botw::guest_to_host<const void>(0x102876d0u);
    self->mSubActions.mSize = 0;
    self->mSubActions.mBuffer = nullptr;
    self->mState = 0u;
    self->mPrevState = 0u;
    return self;
#else
    (void)param;
    return self;
#endif
}

void DemoRootAI::destroy(DemoRootAI* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = botw::guest_to_host<const void>(0x102876d0u);
    u32 cur = self->mSubActions.mBuffer.raw();
    const u32 end = cur + static_cast<u32>(self->mSubActions.size()) * sizeof(gptr<ActionBase>);
    for (; cur != end; cur += sizeof(gptr<ActionBase>)) {
        auto* slot = botw::guest_to_host<gptr<ActionBase>>(cur);
        ActionBase* action = slot->get();
        if (action) {
            const u32 dtor = *botw::guest_to_host<be<u32>>(action->mVtable.raw() + 0x1cu);
            botw::abi::call<void>(dtor, action, 3);
        }
        *slot = nullptr;
    }
    if (void* buf = self->mSubActions.mBuffer.get()) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        auto* heap = botw::abi::call<u8*>(kFindContainHeap, heap_mgr, buf);
        const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(heap + 0x0c));
        const u32 free_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x3cu));
        botw::abi::call<void>(free_fn, heap, self->mSubActions.mBuffer.get());
        self->mSubActions.mSize = 0;
        self->mSubActions.mBuffer = nullptr;
    }
    botw::abi::call<void>(kAiDtor, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool DemoRootAI::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<DemoActorView*>(mActor.get());
    s32 count = static_cast<s16>(*reinterpret_cast<const be<s16>*>(
        reinterpret_cast<const u8*>(actor->mEventSub.get()) + 0xb0));
    if (count <= 0) {
        if (botw::abi::call<u32>(kActorHasTag, actor, 0xfd5643b5u) == 0u)
            return true;
        count = 16;
    }
    auto* h = reinterpret_cast<u8*>(heap);
    if (!h) {
        void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        h = botw::abi::call<u8*>(kGetCurrentHeap, heap_mgr);
    }
    const u32 vtbl = static_cast<u32>(*reinterpret_cast<const be<u32>*>(h + 0x0c));
    const u32 alloc_fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl + 0x34u));
    auto* buf = botw::abi::call<gptr<ActionBase>*>(alloc_fn, h, static_cast<u32>(count) * 4u, 4u);
    if (!buf)
        return false;
    mSubActions.mSize = count;
    mSubActions.mBuffer = buf;
    for (s32 i = 0; i < count; ++i)
        mSubActions.mBuffer.get()[i] = nullptr;
    return true;
#else
    (void)heap;
    return true;
#endif
}

void DemoRootAI::enter_() {
#if BOTW_GUEST_LAYOUT
    mState = static_cast<u16>(static_cast<u16>(mState) & 4u);
    mPrevState = 0u;
    botw::abi::call<void>(kResetOnEnter, this);
    botw::abi::call<void>(kSyncDemoActions, this);
#endif
}

void DemoRootAI::calc_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSyncDemoActions, this);
    u32 cur = mSubActions.mBuffer.raw();
    const u32 end = cur + static_cast<u32>(mSubActions.size()) * sizeof(gptr<ActionBase>);
    for (; cur != end; cur += sizeof(gptr<ActionBase>)) {
        ActionBase* action = (*botw::guest_to_host<gptr<ActionBase>>(cur)).get();
        if (action) {
            const u32 calc_fn = *botw::guest_to_host<be<u32>>(action->mVtable.raw() + 0xa4u);
            botw::abi::call<void>(calc_fn, action);
        }
    }
    const u16 prev = static_cast<u16>(mState);
    mState = 0u;
    mPrevState = prev;
#endif
}

void DemoRootAI::leave_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCleanupSubActions, this);
    auto* actor = reinterpret_cast<DemoActorView*>(mActor.get());
    botw::abi::call<void>(kNotifyDemoLeave, actor->mEventSub->mDemoReceiver.get(), actor);
#endif
}

bool DemoRootAI::handleMessage_(const void* msg) {
#if BOTW_GUEST_LAYOUT
    if (!msg)
        return false;
    const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(msg));
    const u32 get_type_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x24u);
    const auto* msg_type = botw::abi::call<const be<u32>*>(get_type_fn, msg);
    const u32 vtbl2 = *botw::guest_to_host<be<u32>>(botw::host_to_guest(msg));
    const u32 get_val_fn = *botw::guest_to_host<be<u32>>(vtbl2 + 0x34u);
    if (botw::abi::call<s32>(get_val_fn, msg) == -1) {
        const u32 t = static_cast<u32>(*msg_type);
        if (t == 0x00800012u) {
            mState = static_cast<u16>(static_cast<u16>(mState) | 1u);
            return true;
        }
        if (t == 0x00800013u) {
            mState = static_cast<u16>(static_cast<u16>(mState) | 2u);
            return true;
        }
        if (t == 0x00800010u) {
            mState = static_cast<u16>(static_cast<u16>(mState) | 4u);
            return true;
        }
        if (t == 0x00800011u) {
            mState = static_cast<u16>(static_cast<u16>(mState) | 8u);
            return true;
        }
        if (t - 0x00800006u <= 2u)
            return true;
    }

    u32 cur = mSubActions.mBuffer.raw();
    const u32 end = cur + static_cast<u32>(mSubActions.size()) * sizeof(gptr<ActionBase>);
    for (; cur != end; cur += sizeof(gptr<ActionBase>)) {
        ActionBase* action = (*botw::guest_to_host<gptr<ActionBase>>(cur)).get();
        if (action && botw::abi::call<u32>(kActionHandleMessage, action, msg) != 0u)
            return true;
    }
    return false;
#else
    (void)msg;
    return false;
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

void DemoRootAI::getCurrentName(sead::BufferedSafeString* out, const ActionBase* stop_at) const {
#if BOTW_GUEST_LAYOUT
    const char* name = botw::abi::call<const char*>(kActionGetName, this);
    botw::abi::call<s32>(kAppendFormat, out, botw::guest_to_host<const char>(0x102876c0u), name);
    if (vcallGetCurrentChild()) {
        ActionBase* child = vcallGetCurrentChild();
        const u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0xacu);
        botw::abi::call<void>(fn, child, out, stop_at);
    }
    botw::abi::call<s32>(kAppendFormat, out, botw::guest_to_host<const char>(0x102876bcu));
    if (this != stop_at) {
        u32 cur = mSubActions.mBuffer.raw();
        const u32 end = cur + static_cast<u32>(mSubActions.size()) * sizeof(gptr<ActionBase>);
        for (; cur != end; cur += sizeof(gptr<ActionBase>)) {
            ActionBase* action = (*botw::guest_to_host<gptr<ActionBase>>(cur)).get();
            if (action) {
                const u32 fn = *botw::guest_to_host<be<u32>>(action->mVtable.raw() + 0xacu);
                botw::abi::call<void>(fn, action, out, stop_at);
                botw::abi::call<s32>(kAppendFormat, out,
                                     botw::guest_to_host<const char>(0x102876bcu));
            }
        }
    }
    botw::abi::call<s32>(kAppendFormat, out, botw::guest_to_host<const char>(0x102876beu));
#else
    (void)out;
    (void)stop_at;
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

BOTW_EXPORT(0x03156ca8, &DemoRootAI::construct);
BOTW_EXPORT(0x03156d68, &DemoRootAI::destroy);
BOTW_EXPORT(0x03157610, &DemoRootAI::init_);
BOTW_EXPORT(0x0315782c, &DemoRootAI::enter_);
BOTW_EXPORT(0x03157874, &DemoRootAI::calc_);
BOTW_EXPORT(0x03157900, &DemoRootAI::leave_);
BOTW_EXPORT(0x03157a9c, &DemoRootAI::handleAck_);
BOTW_EXPORT(0x03157b68, &DemoRootAI::initChildren);
BOTW_EXPORT(0x03157b9c, &DemoRootAI::getCurrentName);
BOTW_EXPORT(0x031586b4, &DemoRootAI::handlePendingChildChange_);
BOTW_EXPORT(0x031586f0, &DemoRootAI::postLeave);
BOTW_EXPORT(0x031586fc, &DemoRootAI::checkDerivedRuntimeTypeInfo);

} // namespace ksys::act::ai
