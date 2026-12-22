// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOffWaitRevivalAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd88u, 0x10492c90u, 0x102a58f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a58e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a58d0u>>(type);
}

void EventOffWaitRevivalAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x11, static_cast<u8>(0u));
    detail::writeField<u16>(this, 0x12, static_cast<u16>(0u));
}

void EventOffWaitRevivalAction::calc_() {
    if ((detail::readField<u8>(this, 0x11) & 2u) != 0u) {
        void* mgr2 = detail::readGlobalPtr(0x1047c318u);
        if (mgr2 != nullptr && (detail::readField<u32>(mgr2, 0x55c) & 4u) == 0u) {
            detail::setFinished(this);
        }
        return;
    }

    const s8 state = detail::readField<s8>(this, 0x10);
    if (state == 0) {
        if (botw::abi::call<bool>(0x032b5858u, this)) {
            detail::writeField<u16>(this, 0x12, 0u);
            detail::writeField<u8>(this, 0x10, 1u);
        } else {
            detail::writeField<u8>(this, 0x10, 2u);
        }
    } else if (state == 1) {
        const bool keep_waiting = botw::abi::call<bool>(0x032b5974u, this);
        bool timed_out = false;
        if (keep_waiting) {
            const u16 frames = static_cast<u16>(detail::readField<u16>(this, 0x12) + 1u);
            detail::writeField<u16>(this, 0x12, frames);
            timed_out = frames > 600u;
        }
        if (!keep_waiting || timed_out) {
            botw::abi::call<void>(0x032b5a98u, this);
            detail::writeField<u8>(this, 0x10, 2u);
        }
    }

    void* mgr1 = detail::readGlobalPtr(0x1046d5b0u);
    if (mgr1 == nullptr) {
        return;
    }

    const u8 flags = detail::readField<u8>(this, 0x11);
    if ((flags & 1u) == 0u) {
        if (detail::readField<u32>(mgr1, 0x734) == 0u) {
            detail::writeField<u32>(mgr1, 0x730, detail::readField<u32>(mgr1, 0x730) | 8u);
            detail::writeField<u32>(mgr1, 0x734, detail::readField<u32>(mgr1, 0x734) | 2u);
            detail::writeField<u8>(this, 0x11, static_cast<u8>(flags | 1u));
        }
    } else if (detail::readField<s8>(this, 0x10) == 2 &&
               ((detail::readField<u32>(mgr1, 0x734) >> 1) & 1u) == 0u) {
        if (void* mgr2 = detail::readGlobalPtr(0x1047c318u); mgr2 != nullptr) {
            detail::writeField<u32>(mgr2, 0x55c, detail::readField<u32>(mgr2, 0x55c) | 1u);
            detail::writeField<u8>(this, 0x11,
                                   static_cast<u8>(detail::readField<u8>(this, 0x11) | 2u));
        }
    }
}

BOTW_EXPORT(0x032b5844, &EventOffWaitRevivalAction::enter_);
BOTW_EXPORT(0x032b5c64, &EventOffWaitRevivalAction::calc_);
BOTW_EXPORT(0x032b57f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b5f64, &EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
