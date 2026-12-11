#include "Game/Actor/AI/aiVacuumedBombDamageSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct VacuumActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(VacuumActorVtableView, mVtable, 0xe8);

struct VacuumDmgView {
    BOTW_PAD(0x0, 0x1c);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(VacuumDmgView, mVtable, 0x1c);

struct VacuumUnitView {
    be<u32> mVtable;
    u8 mActorLink[0x4];
};
BOTW_CHECK_OFFSET(VacuumUnitView, mActorLink, 0x4);

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void VacuumedBombDamageSelect::enter_(ksys::act::ai::InlineParamPack* params) {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<VacuumActorVtableView*>(rawPtr(mActor));
    const u32 getDmgFn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x3fcu);
    void* dmgRaw = botw::abi::call<void*>(getDmgFn, actor);
#else
    void* dmgRaw = nullptr;
#endif

    using DmgType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x1016d828u>;
    auto* dmg = reinterpret_cast<VacuumDmgView*>(dynamicCast<DmgType>(dmgRaw, 0x1cu));

    using UnitType = sead::RuntimeTypeInfo::TypeNode<0x10487c48u, 0x10487c4cu, 0x1016d838u>;
    void* unitRaw =
        static_cast<void*>(*static_cast<gptr<void>*>(static_cast<void*>(mVacuumUnitSlot)));
    auto* unit = reinterpret_cast<VacuumUnitView*>(dynamicCast<UnitType>(unitRaw, 0x0u));

#if BOTW_GUEST_LAYOUT
    if (dmg != nullptr && unit != nullptr) {
        const u32 fn1 = *botw::guest_to_host<be<u32>>(static_cast<u32>(dmg->mVtable) + 0x124u);
        void* handle1 = botw::abi::call<void*>(fn1, dmg);
        if (botw::abi::call<s32>(0x0378da88u, handle1) != 0) {
            const u32 fn2 = *botw::guest_to_host<be<u32>>(static_cast<u32>(dmg->mVtable) + 0x124u);
            void* handle2 = botw::abi::call<void*>(fn2, dmg);
            if (botw::abi::call<s32>(0x0378daccu, handle2, unit->mActorLink) != 0) {
                botw::abi::call<void>(0x037b8284u, this, guestCString(0x1016d864u, "Bomb"), params);
                return;
            }
        }
    }
#else
    (void)dmg;
    (void)unit;
#endif
    botw::abi::call<void>(0x037b8284u, this, guestCString(0x1016d858u, "Normal"), params);
}

bool VacuumedBombDamageSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e130u, 0x1048e134u, 0x1016d808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016d7f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016d7e8u>>(type);
}

bool VacuumedBombDamageSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool VacuumedBombDamageSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0295b644, (&constructAiZero<VacuumedBombDamageSelect, kAiCtor, 0x1016d894u>));
BOTW_EXPORT(0x0295b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295b70c, &VacuumedBombDamageSelect::enter_);
BOTW_EXPORT(0x0295b954, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295b990, &aiPostLeave);
BOTW_EXPORT(0x0295b99c, &VacuumedBombDamageSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0295ba58, &VacuumedBombDamageSelect::isFinished);
BOTW_EXPORT(0x0295ba94, &VacuumedBombDamageSelect::isFailed);

} // namespace uking::ai
