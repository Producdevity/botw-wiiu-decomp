// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBallDivision.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct RodActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(RodActorRefLocal, 0xc);

} // namespace

void RodMagicPhysBallDivision::destroy(RodMagicPhysBallDivision* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::setVtable(self, 0xc, 0x10096c90u);

    void* links = detail::addOffset(self, 0x13c);
    for (s32 i = 0; i < 3; ++i) {
        void* elem = detail::addOffset(links, i * 0x0c);
        if (botw::abi::call<u32>(0x0378da88u, elem) == 0u)
            continue;

        botw::GuestLocal<RodActorRefLocal> ref;
        ref->mFlag8 = 0u;
        ref->mFlag0 = 0u;
        ref->mVal4 = 0u;

        const s32 proc_id = detail::readField<s32>(elem, 4);
        if (proc_id != -1) {
            void* base = detail::readPtr(elem, 0);
            void* mgr = botw::abi::call<void*>(0x0378d87cu, base);
            const u8 flag8 = detail::readField<u8>(elem, 8);
            void* target =
                botw::abi::call<void*>(0x0378d8dcu, base, proc_id, static_cast<u32>(flag8));
            if (target != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10096bb0u);
                }
                if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485cdcu)) ==
                    0u) {
                    target = nullptr;
                }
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

    botw::abi::call<void>(0x0420cd64u, links, 3u, 0x0cu, 0x02390a84u, 0u, 0u);
    botw::abi::call<void>(0x0238dd94u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(detail::kOperatorDeleteAddr, self);
}

void RodMagicPhysBallDivision::loadParams_() {
    botw::abi::call<void>(0x0238f5bcu, this); // uking::action::RodMagicPhysBall::loadParams_
    getStaticParam(&mDivNum_s, "DivNum");
    getStaticParam(&mDivDist_s, "DivDist");
    getStaticParam(&mDivAngle_s, "DivAngle");
    getStaticParam(&mChildName_s, "ChildName");
}

bool RodMagicPhysBallDivision::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a37cu, 0x1048a378u, 0x10096bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a374u, 0x1048a370u, 0x10096bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x10096ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x10096b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x10096b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096b60u>>(type);
}

void RodMagicPhysBallDivision::leave_() { botw::abi::tail_call<void>(0x0238f574u, this); }

bool RodMagicPhysBallDivision::init_(sead::Heap* heap) {
    constexpr u32 kChemicalPhysBallInit = 0x02140480u;
    if (!botw::abi::call<bool>(kChemicalPhysBallInit, this, heap))
        return false;
    botw::abi::call<void>(0x0238fe94u, this);
    return true;
}

BOTW_EXPORT(0x0238fccc, &RodMagicPhysBallDivision::destroy);
BOTW_EXPORT(0x0239093c, &RodMagicPhysBallDivision::leave_);
BOTW_EXPORT(0x02390940, &RodMagicPhysBallDivision::loadParams_);

BOTW_EXPORT(0x02390b94, &RodMagicPhysBallDivision::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023901e8, &RodMagicPhysBallDivision::init_);

} // namespace uking::action
