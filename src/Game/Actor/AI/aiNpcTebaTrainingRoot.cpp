#include "Game/Actor/AI/aiNpcTebaTrainingRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct FixedSafeString64 {
    gptr<char> mStringTop{};
    gptr<const void> mVtable{};
    be<s32> mBufferSize{};
    char mBuffer[64]{};
};
BOTW_CHECK_SIZE(FixedSafeString64, 0x4c);

} // namespace

bool NpcTebaTrainingRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027b83f0u, this, heap);
}

void NpcTebaTrainingRoot::calc_() {
    botw::abi::call<void>(0x027ba8d0u, this);
    botw::GuestLocal<sead::SafeString> finished_flag(rodataStr<0x101328acu>("Wind_Relic_Finished"));
    bool should_update = false;
    botw::GuestLocal<be<s32>> break_count;
    if (botw::abi::call<u32>(0x02e1cc84u, finished_flag.ptr(), 0u) == 0u) {
        botw::GuestLocal<sead::SafeString> count_flag(
            rodataStr<0x101328ccu>("Wind_Relic_BreakTarget"));
        if (botw::abi::call<u32>(0x02e1dba4u, break_count.ptr(), count_flag.ptr()) != 0u &&
            static_cast<s32>(*break_count) <= 4) {
            should_update = true;
        }
    }

    if (should_update) {
        botw::GuestLocal<FixedSafeString64> target_name;
        target_name->mStringTop = target_name->mBuffer;
#if BOTW_GUEST_LAYOUT
        target_name->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
        target_name->mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, target_name.ptr());
        target_name->mStringTop[0] = '\0';
#if BOTW_GUEST_LAYOUT
        target_name->mVtable = gptr<const void>::from_raw(0x1013281cu);
#endif
        botw::abi::call<void>(0x030b0e10u, target_name.ptr(), rodataStr<0x101328a4u>("%s_%02d"),
                              rodataStr<0x101328c0u>("BreakTarget"),
                              static_cast<s32>(*break_count) - 1);
        botw::abi::call<void>(0x02b5697cu, mTrainingTargetCtrl, target_name.ptr(), 0.0f);
    }
    botw::abi::call<void>(0x02b5698cu, mTrainingTargetCtrl);
}

void NpcTebaTrainingRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NpcTebaTrainingRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cee0u, 0x1048cee4u, 0x10132874u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10132864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101327dcu>>(type);
}

void NpcTebaTrainingRoot::loadParams_() { botw::abi::call<void>(0x027bdaacu, this); }

BOTW_EXPORT(0x027cbc5c, &NpcTebaTrainingRoot::init_);
BOTW_EXPORT(0x027cbcbc, &NpcTebaTrainingRoot::calc_);
BOTW_EXPORT(0x027cbdec, &NpcTebaTrainingRoot::leave_);
BOTW_EXPORT(0x027cc03c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cc078, &aiPostLeave);
BOTW_EXPORT(0x027cc08c, &NpcTebaTrainingRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027cbdf0, &NpcTebaTrainingRoot::loadParams_);

} // namespace uking::ai
