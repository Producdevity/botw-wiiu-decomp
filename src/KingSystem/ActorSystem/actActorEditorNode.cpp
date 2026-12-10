// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

class ActorEditorNode {
  public:
    struct ConnectArg {
        gptr<void> actor;
        sead::SafeString name;
        be<s32> id;
    };
    BOTW_CHECK_OFFSET(ConnectArg, actor, 0x00);
    BOTW_CHECK_OFFSET(ConnectArg, name, 0x04);
    BOTW_CHECK_OFFSET(ConnectArg, id, 0x0c);

    void disconnect();
    void connect(const ConnectArg& arg);
    void onAiEnter();

    be<u8> mIsConnected;
    BOTW_PAD(0x01, 0x03);
    gptr<void> mActor;
    sead::SafeString mName;
    be<s32> mActorId;
};
BOTW_CHECK_OFFSET(ActorEditorNode, mIsConnected, 0x00);
BOTW_CHECK_OFFSET(ActorEditorNode, mActor, 0x04);
BOTW_CHECK_OFFSET(ActorEditorNode, mName, 0x08);
BOTW_CHECK_OFFSET(ActorEditorNode, mActorId, 0x10);

void ActorEditorNode::disconnect() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<u8>(mIsConnected) == 0u)
        return;

    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kSendEditorMsg = 0x03823df4u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kEditorMgrInstance = 0x1047c448u;

    botw::GuestLocal<sead::FixedSafeString<256>> msg(sead::SafeString::NoInitTag{});
    msg->mStringTop = msg->mBuffer;
    msg->mVtable = gptr<const void>::from_raw(0x10263950u);
    msg->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, msg.ptr());
    msg->mBuffer[0] = static_cast<char>(*botw::guest_to_host<const u8>(0x10263a00u));
    msg->mVtable = gptr<const void>::from_raw(0x10325b24u);

    mName.callAssureTermination();
    botw::abi::call<s32>(kBufferedSafeStringFormat, msg.ptr(),
                         botw::guest_to_host<const char>(0x10325bfcu), mName.mStringTop.get(),
                         static_cast<s32>(mActorId));

    msg->callAssureTermination();
    void* mgr = botw::guest_to_host<gptr<void>>(kEditorMgrInstance)->get();
    botw::abi::call<void>(kSendEditorMsg, mgr, botw::guest_to_host<const char>(0x10325c18u),
                          msg->mStringTop.get(), 0u, 0u);

    msg->callAssureTermination();
    mgr = botw::guest_to_host<gptr<void>>(kEditorMgrInstance)->get();
    botw::abi::call<void>(kSendEditorMsg, mgr, botw::guest_to_host<const char>(0x10325c24u),
                          msg->mStringTop.get(), 0u, 0u);

    mActor = nullptr;
    botw::abi::call<void>(kSafeStringAssign, &mName,
                          botw::guest_to_host<const sead::SafeString>(0x10549fecu));
    mIsConnected = 0;
    mActorId = -1;
#endif
}

void ActorEditorNode::connect(const ConnectArg& arg) {
#if BOTW_GUEST_LAYOUT
    if (static_cast<u8>(mIsConnected) == 1u)
        return;

    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kSendEditorMsg = 0x03823df4u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kEditorMgrInstance = 0x1047c448u;

    mActor = arg.actor;
    botw::abi::call<void>(kSafeStringAssign, &mName, &arg.name);
    mActorId = arg.id;

    botw::GuestLocal<sead::FixedSafeString<256>> msg(sead::SafeString::NoInitTag{});
    msg->mStringTop = msg->mBuffer;
    msg->mVtable = gptr<const void>::from_raw(0x10263950u);
    msg->mBufferSize = 256;
    botw::abi::call<void>(kBufferedSafeStringInit, msg.ptr());
    msg->mBuffer[0] = static_cast<char>(*botw::guest_to_host<const u8>(0x10263a00u));
    msg->mVtable = gptr<const void>::from_raw(0x10325b24u);

    mName.callAssureTermination();
    botw::abi::call<s32>(kBufferedSafeStringFormat, msg.ptr(),
                         botw::guest_to_host<const char>(0x10325c30u), mName.mStringTop.get(),
                         static_cast<s32>(mActorId));

    msg->callAssureTermination();
    void* mgr = botw::guest_to_host<gptr<void>>(kEditorMgrInstance)->get();
    botw::abi::call<void>(kSendEditorMsg, mgr, botw::guest_to_host<const char>(0x10325c48u),
                          msg->mStringTop.get(), 0u, 0u);

    msg->callAssureTermination();
    mgr = botw::guest_to_host<gptr<void>>(kEditorMgrInstance)->get();
    botw::abi::call<void>(kSendEditorMsg, mgr, botw::guest_to_host<const char>(0x10325c54u),
                          msg->mStringTop.get(), 0u, 0u);

    mIsConnected = 1;
#else
    (void)arg;
#endif
}

void ActorEditorNode::onAiEnter() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<u8>(mIsConnected) != 1u)
        return;

    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kSendEditorMsg = 0x03823df4u;
    constexpr u32 kEditorMgrInstance = 0x1047c448u;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);

    botw::GuestLocal<sead::FixedSafeString<512>> ai_info(sead::SafeString::NoInitTag{});
    ai_info->mStringTop = ai_info->mBuffer;
    ai_info->mVtable = gptr<const void>::from_raw(0x10263950u);
    ai_info->mBufferSize = 512;
    botw::abi::call<void>(kBufferedSafeStringInit, ai_info.ptr());
    ai_info->mBuffer[0] = static_cast<char>(nul);
    ai_info->mVtable = gptr<const void>::from_raw(0x10325b8cu);

    auto* actor = static_cast<u8*>(mActor.get());
    if (actor) {
        const u32 vtbl_addr = static_cast<u32>(*reinterpret_cast<const be<u32>*>(actor + 0x0c));
        const u32 fn = static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0xacu));
        botw::abi::call<void>(fn, actor, ai_info.ptr(), 0u);
    }

    botw::GuestLocal<sead::FixedSafeString<768>> msg(sead::SafeString::NoInitTag{});
    msg->mStringTop = msg->mBuffer;
    msg->mVtable = gptr<const void>::from_raw(0x10263950u);
    msg->mBufferSize = 768;
    botw::abi::call<void>(kBufferedSafeStringInit, msg.ptr());
    msg->mBuffer[0] = static_cast<char>(nul);
    msg->mVtable = gptr<const void>::from_raw(0x10325bc4u);

    mName.callAssureTermination();
    ai_info->callAssureTermination();
    botw::abi::call<s32>(kBufferedSafeStringFormat, msg.ptr(),
                         botw::guest_to_host<const char>(0x10325c60u), mName.mStringTop.get(),
                         static_cast<s32>(mActorId), ai_info->mStringTop.get());

    msg->callAssureTermination();
    void* mgr = botw::guest_to_host<gptr<void>>(kEditorMgrInstance)->get();
    botw::abi::call<void>(kSendEditorMsg, mgr, botw::guest_to_host<const char>(0x10325c8cu),
                          msg->mStringTop.get(), 0u, 0u);
#endif
}

BOTW_EXPORT(0x038404b0, &ActorEditorNode::disconnect);
BOTW_EXPORT(0x03840640, &ActorEditorNode::connect);

} // namespace ksys::act
