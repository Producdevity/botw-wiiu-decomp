// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimidityEnemyDrawback.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void setChildTargetPos(ksys::act::ai::ActionBase* child, void* target_pos) {
    botw::GuestLocal<sead::SafeString> target_key(sead::SafeString::fromGuestAddr(0x1016aaa0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02936d4cu;
    child->setDynamicParamImpl<0x0293709cu>(target_pos, target_key.ptr(), setter.ptr());
}

void updateFleeOrRunChild(TimidityEnemyDrawback* self) {
    if (botw::abi::call<u32>(0x029360b0u, self) == 0u) {
        botw::abi::call<void>(0x0293622cu, self);
    } else {
        botw::abi::call<void>(0x02936184u, self);
    }
}

} // namespace

void TimidityEnemyDrawback::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mEscapeDistFromHome_s, "EscapeDistFromHome");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TimidityEnemyDrawback::init_(sead::Heap* heap) { return true; }

void TimidityEnemyDrawback::calc_() {
    ksys::act::ai::ActionBase* const child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        botw::GuestLocal<sead::SafeString> warn_key(sead::SafeString::fromGuestAddr(0x1016aa90u));
        if (botw::abi::call<u32>(0x037b82e8u, this, warn_key.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x02936000u, this) != 0u) {
                mIsRunAway = 1u;
                botw::abi::call<void>(0x0293622cu, this);
            } else {
                botw::abi::call<void>(0x029362d4u, this);
            }
        } else if (callVirtual<u32>(0x2cu) != 0u) {
            setFinished();
        } else {
            setFailed();
        }
        if (mIsRunAway != 0u && botw::abi::call<u32>(0x02936000u, this) == 0u)
            mIsRunAway = 0u;
        return;
    }

    if (child->callVirtual<u32>(0x34u) != 0u) {
        botw::GuestLocal<sead::SafeString> warn_key(sead::SafeString::fromGuestAddr(0x1016aa90u));
        if (botw::abi::call<u32>(0x037b82e8u, this, warn_key.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> rage_key(
                sead::SafeString::fromGuestAddr(0x1016aa98u));
            const u32 is_rage = botw::abi::call<u32>(0x037b82e8u, this, rage_key.ptr());
            const u32 los_ok = botw::abi::call<u32>(0x02936408u, this);
            const f32 zero = detail::readGlobal<f32>(0x1016aa30u);
            const f32 step = detail::readGlobal<f32>(0x1016aa80u);
            if ((los_ok & 0xffu) != 0u) {
                botw::abi::call<void>(0x0379241cu, &mLostTimer, step);
            } else {
                mLostTimer.start();
                setChildTargetPos(child, detail::ptrOf(mTargetPos_d));
            }

            if (!(static_cast<f32>(mLostTimer.mTime) > zero)) {
                setFinished();
                return;
            }

            if (is_rage != 0u) {
                if (botw::abi::call<u32>(0x02936000u, this) == 0u) {
                    botw::abi::call<void>(0x029362d4u, this);
                } else if (mIsRunAway != 0u) {
                    updateFleeOrRunChild(this);
                }
            } else if (botw::abi::call<u32>(0x02936000u, this) != 0u) {
                updateFleeOrRunChild(this);
            }
        }
    }

    if (mIsRunAway != 0u && botw::abi::call<u32>(0x02936000u, this) == 0u)
        mIsRunAway = 0u;
}

void TimidityEnemyDrawback::leave_() {}

bool TimidityEnemyDrawback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e064u, 0x1048e060u, 0x1016aa20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016aa10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016aa00u>>(type);
}

BOTW_EXPORT(0x02936ab0, &TimidityEnemyDrawback::loadParams_);

BOTW_EXPORT(0x02935fa4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02935ff8, &TimidityEnemyDrawback::init_);
BOTW_EXPORT(0x0293653c, &TimidityEnemyDrawback::calc_);
BOTW_EXPORT(0x02936aac, &TimidityEnemyDrawback::leave_);
BOTW_EXPORT(0x02937230, &TimidityEnemyDrawback::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
