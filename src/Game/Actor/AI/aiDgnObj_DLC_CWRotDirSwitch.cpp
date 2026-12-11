#include "Game/Actor/AI/aiDgnObj_DLC_CWRotDirSwitch.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct CWRotDirMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mActiveIdx{};
    BOTW_PAD(0x18, 0xa64);
    be<u32> mFlagsA7C{};
    be<u32> mSlotFlags[2]{};
};
BOTW_CHECK_OFFSET(CWRotDirMgrView, mActiveIdx, 0x14);
BOTW_CHECK_OFFSET(CWRotDirMgrView, mFlagsA7C, 0xa7c);
BOTW_CHECK_OFFSET(CWRotDirMgrView, mSlotFlags, 0xa80);

} // namespace

void DgnObj_DLC_CWRotDirSwitch::calc_() {
    auto* mgr = rawPtr(botw::global_at<gptr<CWRotDirMgrView>, 0x10463748u>());
    if (!mgr || !mActor)
        return;
    if ((static_cast<u32>(mgr->mFlagsA7C) & 0x08u) == 0u)
        return;

    const u32 idx = static_cast<u32>(mgr->mActiveIdx) ^ 1u;
#if BOTW_GUEST_LAYOUT
    const u32 slot_addr =
        static_cast<u32>(botw::host_to_guest(mgr) + 0xa80u + ((idx << 2u) & 0xfffffffcu));
    const u32 slot_flags = static_cast<u32>(*botw::guest_to_host<be<u32>>(slot_addr));
#else
    const u32 slot_flags = static_cast<u32>(mgr->mSlotFlags[idx & 1u]);
#endif
    const char* off_name = rodataStr<0x100dfe48u>("Off");
    const char* on_name = rodataStr<0x100dfe4cu>("On");
    if ((slot_flags & 1u) != 0u) {
        if (aiIsCurrentChildRaw(this, off_name)) {
            aiChangeChildRaw(this, on_name);
        }
    } else {
        if (aiIsCurrentChildRaw(this, on_name)) {
            aiChangeChildRaw(this, off_name);
        }
    }
}

bool DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9b0u, 0x1048b9b4u, 0x100dfe34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfe24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfe14u>>(type);
}

BOTW_EXPORT(0x02561000, (&constructAiZero<DgnObj_DLC_CWRotDirSwitch, kAiCtor, 0x100dfe58u>));
BOTW_EXPORT(0x02561064, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025610d0, &DgnObj_DLC_CWRotDirSwitch::calc_);
BOTW_EXPORT(0x02561254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561290, &aiPostLeave);
BOTW_EXPORT(0x0256129c, &DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
