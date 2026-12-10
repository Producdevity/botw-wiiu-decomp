// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelDirSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void LynelDirSelect::loadParams_() {
    getStaticParam(&mBasePosOffsetFront_s, "BasePosOffsetFront");
    getStaticParam(&mBasePosOffsetBack_s, "BasePosOffsetBack");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mIsCheckOnlyXZ_s, "IsCheckOnlyXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelDirSelect::init_(sead::Heap* heap) { return true; }

void LynelDirSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027418f4u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10121de4u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);

    const u32 dir = botw::abi::call<u32>(0x02741158u, this);
    if (dir <= 3u) {
        static const char* const kDirNames[4] = {
            rodataStr<0x10121df0u>("前"),
            rodataStr<0x10121df4u>("後"),
            rodataStr<0x10121df8u>("左"),
            rodataStr<0x10121dfcu>("右"),
        };
        aiChangeChildRaw(this, kDirNames[dir],
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    }
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02741990u, 0u, 0u);
}

void LynelDirSelect::leave_() {}

bool LynelDirSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cad8u, 0x1048cad4u, 0x10121db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121d98u>>(type);
}

bool LynelDirSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelDirSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x027415f0, &LynelDirSelect::loadParams_);

BOTW_EXPORT(0x02741014, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02741068, &LynelDirSelect::init_);
BOTW_EXPORT(0x027413dc, &LynelDirSelect::enter_);
BOTW_EXPORT(0x027415ec, &LynelDirSelect::leave_);
BOTW_EXPORT(0x02741d10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02741d58, &LynelDirSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02741e14, &LynelDirSelect::isFinished);

BOTW_EXPORT(0x02741e50, &LynelDirSelect::isFailed);

} // namespace uking::ai
