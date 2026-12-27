// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSwapPartsItemFromDropTable.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

using SwapPartsEnemyTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1005a5bcu>;
using SwapPartsActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1005a57cu>;

struct SwapPartsActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(SwapPartsActorRef, 0x0c);

} // namespace

bool ForkSwapPartsItemFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e2cu, 0x10488e30u, 0x1005a56cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1005a4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a4d4u>>(type);
}

bool ForkSwapPartsItemFromDropTable::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkSwapPartsItemFromDropTable::calc_() {
    botw::abi::call<void>(0x0221da14u, this);

    const auto* enemy_type = SwapPartsEnemyTypeNode::get();
    void* enemy = detail::ptrOf(mActor);
    if (!enemy || !detail::vcallAt<bool>(enemy, 0xe8, 0x0c, enemy_type)) {
        detail::setFailed(this);
        return;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    bool all_done = true;

    for (u32 i = 0; i < 5u; ++i) {
        void* slot = detail::fieldPtr(this, 0x40 + static_cast<s32>(i * 8u));
        if (detail::readField<u32>(slot, 0x0) == 0u && detail::readField<u8>(slot, 0x4) == 0u)
            continue;

        if (botw::abi::call<u32>(0x0378c788u, slot) == 0u) {
            if (botw::abi::call<u32>(0x0378c7b0u, slot) != 0u)
                botw::abi::call<void>(0x0378c840u, slot);
            else
                all_done = false;
            continue;
        }

        void* part = botw::abi::call<void*>(0x0378c980u, slot);
        const auto* actor_type = SwapPartsActorTypeNode::get();
        if (!part || !detail::vcallAt<bool>(part, 0xe8, 0x0c, actor_type))
            continue;

        const void* key = detail::fieldPtr(this, 0x18 + static_cast<s32>(i * 8u));
        if (detail::readField<u8>(detail::readPtr(key, 0x0), 0x0) == nul) {
            botw::abi::call<void>(0x0378a374u, part, 0u);
            continue;
        }

        botw::abi::call<void>(0x0378a24cu, part, 0u);
        void* link = botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(enemy, 0xbf0), key);

        botw::GuestLocal<SwapPartsActorRef> ref{};
        if (detail::readField<s32>(link, 0x4) == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* link_base = detail::readPtr(link, 0x0);
            void* mgr = botw::abi::call<void*>(0x0378d87cu, link_base);
            void* target =
                botw::abi::call<void*>(0x0378d8dcu, link_base, detail::readField<s32>(link, 0x4),
                                       detail::readField<u8>(link, 0x8));
            if (target != nullptr) {
                if (!detail::vcallAt<bool>(target, 0xe8, 0x0c, SwapPartsActorTypeNode::get()))
                    target = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        }

        botw::abi::call<u32>(0x030e0984u, ref.ptr(), nullptr);
        botw::abi::call<void>(0x031271a8u, detail::fieldPtr(enemy, 0xbf0), key);
        botw::abi::call<u32>(0x03126e5cu, detail::fieldPtr(enemy, 0xbf0), key, part);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    if (all_done)
        botw::abi::call<void>(0x0221da90u, this);
}

void ForkSwapPartsItemFromDropTable::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkSwapPartsItemFromDropTable::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mPartsKey0_s, "PartsKey0");
    getStaticParam(&mPartsKey1_s, "PartsKey1");
    getStaticParam(&mPartsKey2_s, "PartsKey2");
    getStaticParam(&mPartsKey3_s, "PartsKey3");
    getStaticParam(&mPartsKey4_s, "PartsKey4");
}

BOTW_EXPORT(0x02224b20, &ForkSwapPartsItemFromDropTable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02223f04, &ForkSwapPartsItemFromDropTable::init_);
BOTW_EXPORT(0x02224178, &ForkSwapPartsItemFromDropTable::calc_);
BOTW_EXPORT(0x022244ec, &ForkSwapPartsItemFromDropTable::leave_);
BOTW_EXPORT(0x022244f0, &ForkSwapPartsItemFromDropTable::loadParams_);

} // namespace uking::action
