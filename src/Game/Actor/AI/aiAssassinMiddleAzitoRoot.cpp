// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleAzitoRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

AssassinMiddleAzitoRoot* AssassinMiddleAzitoRoot::construct(AssassinMiddleAzitoRoot* self,
                                                            const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<AssassinMiddleAzitoRoot*>(kOperatorNew, 0x3bcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02672f1cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100d05a8u);

    for (u32 off = 0x2d8u; off <= 0x2e8u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x2f0u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x2fcu) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x300u) = 0x08000040u;
    fieldAt<u8>(self, 0x304u) = 0u;
    fieldAt<be<u32>>(self, 0x308u) = 0x100d018cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x30cu);
    fieldAt<be<u32>>(self, 0x318u) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x31cu);
    fieldAt<be<u32>>(self, 0x328u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x32cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x330u) = 0u;
    fieldAt<be<u32>>(self, 0x334u) = 0u;
    fieldAt<u8>(self, 0x338u) = 0u;

    fieldAt<be<u32>>(self, 0x33cu) = 0x101ad068u;
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x340u, 10u, 12u, 0x024fd814u);
    fieldAt<u8>(self, 0x3b8u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void AssassinMiddleAzitoRoot::loadParams_() {
    botw::abi::call<void>(0x02673084u, this); // base::loadParams_
    getStaticParam(&mEntryPoint_s, "EntryPoint");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mLikeItem_s, "LikeItem");
}

bool AssassinMiddleAzitoRoot::handleMessage_(const ksys::Message& msg) {
    if (botw::abi::call<u32>(0x025c6f80u, this, &msg) != 0u || msgType(msg) == 0x08000040u)
        return true;

    if (botw::abi::call<u32>(0x02b3464cu, reinterpret_cast<u8*>(this) + 0x31cu, &msg) == 0u)
        return false;

    constexpr uking::actor::RuntimeType kProcType{0x10485cd8u, 0x10485cdcu, 0x100d0124u};
    uking::actor::ActorAccess access;
    access.acquire<kProcType>(fieldAt<uking::actor::ProcLink>(this, 0x31cu));

    const auto* self_name = reinterpret_cast<const sead::SafeString*>(
        reinterpret_cast<const u8*>(rawPtr(mActor)) + 0x4);
    const auto* target_name = botw::abi::call<const sead::SafeString*>(0x030e0578u, access.ptr());
    if (!self_name->isEqual(*target_name))
        return true;

    constexpr uking::actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x100d01e4u};
    auto* enemy = uking::actor::dynamicCast<uking::actor::ActorView, kEnemyType>(rawPtr(mActor));
    if (enemy != nullptr && (static_cast<u32>(fieldAt<be<u32>>(enemy, 0xa0cu)) & 0x200u) == 0u) {
        mDemoName_s.callAssureTermination();
        const char* demo_name = mDemoName_s.cstr();
        mEntryPoint_s.callAssureTermination();

        botw::GuestLocal<LocalStorage<0x11cu>> event_arg{};
        botw::abi::call<void>(0x031cf5fcu, event_arg.ptr(), demo_name, mEntryPoint_s.cstr(),
                              botw::global_ptr_at<const u8, 0x100d0594u>());
        botw::abi::call<void>(0x031ce010u, rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>()),
                              event_arg.ptr(), rawPtr(mActor));
        fieldAt<be<u32>>(enemy, 0xa0cu) =
            static_cast<u32>(fieldAt<be<u32>>(enemy, 0xa0cu)) | 0x200u;
        botw::abi::call<void>(0x031cf8d0u, event_arg.ptr(), 2u);
    }
    return true;
}

BOTW_EXPORT(0x024faf5c, &AssassinMiddleAzitoRoot::construct);
BOTW_EXPORT(0x024fb9e0, &AssassinMiddleAzitoRoot::loadParams_);
BOTW_EXPORT(0x024fc654, &AssassinMiddleAzitoRoot::handleMessage_);

BOTW_EXPORT(0x024fdc94, &aiHandlePendingChildChange);

} // namespace uking::ai
