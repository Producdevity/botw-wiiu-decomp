// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeSpecControllerRumble.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

TimeSpecControllerRumble* TimeSpecControllerRumble::construct(TimeSpecControllerRumble* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<TimeSpecControllerRumble*>(botw::abi::call<void*>(0x0308e578u, 0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100b2d24u);
    self->mPattern_s = nullptr;
    self->mIsWait_d = nullptr;
    self->mSeconds_d = nullptr;
    const u64 now = botw::abi::call<u64>(0x040050a8u);
    self->mStartTimeHi = static_cast<u32>(now >> 32);
    self->mStartTimeLo = static_cast<u32>(now);
    return self;
}

bool TimeSpecControllerRumble::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048acbcu, 0x1048acc0u, 0x100b2cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2cd0u>>(type);
}

void TimeSpecControllerRumble::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* rumbleMgr = detail::readGlobalPtr(0x10463fe8u);
    if (!rumbleMgr) {
        return;
    }
    const u32 pattern = static_cast<u32>(*mPattern_s);
    u32 kind = 3;
    if (pattern <= 2) {
        kind = detail::readGlobal<u8>(0x100b2d00u + pattern);
    }
    botw::GuestLocal<be<u32>> kindArg(kind);
    botw::abi::call<void>(0x02daa704u, rumbleMgr, kindArg.ptr(), static_cast<u32>(*mSeconds_d));
    const u64 now = botw::abi::call<u64>(0x040050a8u);
    mStartTimeHi = static_cast<u32>(now >> 32);
    mStartTimeLo = static_cast<u32>(now);
}

void TimeSpecControllerRumble::calc_() {
    if (detail::readBool(*mIsWait_d)) {
        const u64 now = botw::abi::call<u64>(0x040050a8u);
        const u64 start = (static_cast<u64>(static_cast<u32>(mStartTimeHi)) << 32) |
                          static_cast<u32>(mStartTimeLo);
        const u64 ticksPerSecond = (static_cast<u64>(detail::readGlobal<u32>(0x1054ab18u)) << 32) |
                                   detail::readGlobal<u32>(0x1054ab1cu);
        const s64 elapsed = botw::abi::call<s64>(0x04211df0u, now - start, ticksPerSecond);
        const s64 seconds = static_cast<s32>(*mSeconds_d);
        if (seconds > elapsed) {
            return;
        }
        if (void* rumbleMgr = detail::readGlobalPtr(0x10463fe8u)) {
            botw::abi::call<void>(0x02daae94u, rumbleMgr);
        }
    }
    detail::setFinished(this);
}

bool TimeSpecControllerRumble::init_(sead::Heap* heap) { return true; }

void TimeSpecControllerRumble::leave_() {}

void TimeSpecControllerRumble::loadParams_() {
    getStaticParam(&mPattern_s, "Pattern");
    getDynamicParam(&mSeconds_d, "Seconds");
    getDynamicParam(&mIsWait_d, "IsWait");
}

BOTW_EXPORT(0x0242b798, &TimeSpecControllerRumble::construct);
BOTW_EXPORT(0x0242c0e4, &TimeSpecControllerRumble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242b830, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242b884, &TimeSpecControllerRumble::init_);
BOTW_EXPORT(0x0242b88c, &TimeSpecControllerRumble::enter_);
BOTW_EXPORT(0x0242b924, &TimeSpecControllerRumble::calc_);
BOTW_EXPORT(0x0242b9d0, &TimeSpecControllerRumble::leave_);
BOTW_EXPORT(0x0242b9d4, &TimeSpecControllerRumble::loadParams_);

} // namespace uking::action
