#include "Game/Actor/AI/aiShootingStarRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ShootingStarMgrView {
    BOTW_PAD(0x0, 0x45c);
    be<u32> mCount;
    BOTW_PAD(0x460, 0x4);
    gptr<gptr<void>> mEntries;
};
BOTW_CHECK_OFFSET(ShootingStarMgrView, mCount, 0x45c);
BOTW_CHECK_OFFSET(ShootingStarMgrView, mEntries, 0x464);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void ShootingStarRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* mgr = rawPtr(botw::global_at<gptr<ShootingStarMgrView>, 0x1047be88u>());
    if (mgr == nullptr)
        return;

    void* entry = nullptr;
    if (static_cast<u32>(mgr->mCount) > 2u)
        entry = rawPtr(rawPtr(mgr->mEntries)[2]);
    if (entry == nullptr)
        return;

    if (botw::abi::call<u32>(0x0364f02cu, entry) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x028a0768u);
        pack->mCount = 0;

        const auto& gvec = botw::global_at<sead::Vector3f, 0x10549de8u>();
        botw::GuestLocal<sead::Vector3f> neg_vec;
        neg_vec->x = -static_cast<f32>(gvec.x);
        neg_vec->y = -static_cast<f32>(gvec.y);
        neg_vec->z = -static_cast<f32>(gvec.z);

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10152b90u>("HitGroundAngle"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), neg_vec.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x10152ba0u>("光の柱を出す"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028a0804u, 0u, 0u);
    } else {
        aiChangeChildRaw(this, rodataStr<0x10152b80u>("飛んでいく"), nullptr);
    }
}

bool ShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da40u, 0x1048da44u, 0x10152b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152b50u>>(type);
}

BOTW_EXPORT(0x028a01a4, (&constructAiZero<ShootingStarRoot, kAiCtor, 0x10152c04u>));
BOTW_EXPORT(0x028a0208, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a0264, &ShootingStarRoot::enter_);
BOTW_EXPORT(0x028a08c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a08fc, &aiPostLeave);
BOTW_EXPORT(0x028a0908, &ShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
