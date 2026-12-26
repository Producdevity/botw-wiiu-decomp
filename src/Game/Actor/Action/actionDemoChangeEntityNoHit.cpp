// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoChangeEntityNoHit.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

} // namespace

bool DemoChangeEntityNoHit::oneShot_() {
    void* comp = detail::readPtr(rawPtr(mActor), 0x3a0);
    if (!comp)
        return false;

    const u32 list_key = botw::abi::call<u32>(0x02c19614u);
    void* list = botw::abi::call<void*>(0x034bcbbcu, comp, list_key);
    if (list) {
        s32 count = detail::readField<s32>(list, 0x0c);
        for (s32 i = 0; i < count; ++i) {
            const u32 ucount = detail::readField<u32>(list, 0x0c);
            void* elem = (static_cast<u32>(i) < ucount)
                             ? detail::readPtr(detail::readPtr(list, 0x14), i * 4)
                             : nullptr;
            if (elem) {
                if (static_cast<u32>(*rawPtr(mSetMotionType_s)) == 0u) {
                    botw::abi::call<void>(0x034c1264u, comp, elem);
                } else {
                    botw::GuestLocal<be<u32>> mode(0x13u);
                    botw::abi::call<void>(0x03487360u, elem, mode.ptr());
                }
                const u32 motion_type = *rawPtr(mSetMotionType_s);
                if (motion_type < 3u)
                    botw::abi::call<void>(0x03489294u, elem, motion_type);
            }
            count = detail::readField<s32>(list, 0x0c);
        }
    }
    return true;
}

void DemoChangeEntityNoHit::loadParams_() {
    getStaticParam(&mSetMotionType_s, "SetMotionType");
    getStaticParam(&mIsNoHit_s, "IsNoHit");
}

bool DemoChangeEntityNoHit::init_(sead::Heap* heap) { return true; }

bool DemoChangeEntityNoHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e00u, 0x10487e04u, 0x1002f9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f9b8u>>(type);
}

BOTW_EXPORT(0x02154e94, &DemoChangeEntityNoHit::loadParams_);

BOTW_EXPORT(0x02154cbc, &constructAction<DemoChangeEntityNoHit, 0x1002fa08u>);
BOTW_EXPORT(0x02154d2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02154d80, &DemoChangeEntityNoHit::oneShot_);
BOTW_EXPORT(0x02154e8c, &DemoChangeEntityNoHit::init_);
BOTW_EXPORT(0x02154fec, &DemoChangeEntityNoHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
