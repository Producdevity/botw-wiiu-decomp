// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwitchHang.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwitchHang::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490080u, 0x10491124u, 0x101daf5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101daf4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101daf2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101daf1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101daf0cu>>(type);
}

void PlayerSwitchHang::calc_() {
    using SwitchActorTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101daf3cu>;

    void* actor = detail::ptrOf(mActor);
    void* target = botw::abi::call<void*>(0x0378de50u, detail::fieldPtr(actor, 0x101c), 0u, 0u);
    const auto* rtti = SwitchActorTypeNode::get();
    if (target == nullptr || !detail::vcallAt<bool>(target, 0xe8, 0xc, rtti)) {
        detail::setFinished(this);
        return;
    }

    void* target_ref = botw::abi::call<void*>(
        0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x101c), 0u, 0u);
    if (target_ref == nullptr ||
        !detail::vcallAt<bool>(target_ref, 0xe8, 0xc, SwitchActorTypeNode::get())) {
        target_ref = nullptr;
    }
    botw::abi::call<void>(0x02ce7384u, this, detail::fieldPtr(target_ref, 0x1f8));

    void* sub394 = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<bool>(0x0370e3bcu, sub394, 0u, 0u)) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101daf84u),
                              1u, detail::readGlobal<f32>(0x101daf70u));
    } else {
        botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(0x101daf84u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        cur_as->callAssureTermination();
        cur_as->callAssureTermination();
        expected->callAssureTermination();

        const char* a = detail::ptrOf(cur_as->mStringTop);
        const char* b = detail::ptrOf(expected->mStringTop);
        bool equal = (a == b);
        if (!equal) {
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 ca = static_cast<u8>(a[i]);
                const u8 cb = static_cast<u8>(b[i]);
                if (ca != cb)
                    break;
                if (ca == nul) {
                    equal = true;
                    break;
                }
            }
        }
        if (equal && detail::readField<s32>(detail::ptrOf(mActor), 0x16dc) == 1) {
            detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        }
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerSwitchHang::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce75ec, &PlayerSwitchHang::calc_);
BOTW_EXPORT(0x02ce7c7c, &PlayerSwitchHang::isChangeable);
BOTW_EXPORT(0x02ce7ae8, &PlayerSwitchHang::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce7c28, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce6e8c, &constructActionWithPad<PlayerSwitchHang, 0x101dafa4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
