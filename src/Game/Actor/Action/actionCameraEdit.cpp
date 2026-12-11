// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraEdit.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {
struct CameraEditParamBlock {
    gptr<const char> mNormal;
    gptr<const char> mLockOn;
    gptr<const char> mWall;
    gptr<const char> mNormalSubject;
    gptr<const char> mBow;
    gptr<const char> mBowSquat;
    gptr<const char> mBowLockOn;
};
BOTW_CHECK_SIZE(CameraEditParamBlock, 0x1c);

void loadStaticStrOrDefault(CameraEdit* self, gptr<const char>* out, u32 key_addr,
                            u32 default_addr) {
    botw::GuestLocal<sead::SafeString> key(static_cast<const char*>(detail::globalPtr(key_addr)));
    if (botw::abi::call<u32>(0x030e9db4u, self, out, &*key) != 1u) {
#if BOTW_GUEST_LAYOUT
        *out = gptr<const char>::from_raw(default_addr);
#else
        *out = static_cast<const char*>(detail::globalPtr(default_addr));
#endif
    }
}
} // namespace

bool CameraEdit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf4u, 0x10490554u, 0x101b3890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101b3880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b3870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b3860u>>(type);
}

void CameraEdit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    auto* gval_1 = detail::readGlobalPtr(0x1049054cu);
    if (gval_1 != nullptr) {
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10490550u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        void* obj_3 = botw::abi::call<void*>(0x02c02cf8u, detail::ptrOf(mActor));
        u32 val_4 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(obj_3, 0x0, static_cast<u32>(val_4));
        u32 val_5 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(obj_3, 0x4, static_cast<u32>(val_5));
        u32 val_6 = detail::readField<u32>(this, 0x18);
        detail::writeField<u32>(obj_3, 0x8, static_cast<u32>(val_6));
        u32 val_7 = detail::readField<u32>(this, 0x1c);
        detail::writeField<u32>(obj_3, 0xc, static_cast<u32>(val_7));
        u32 val_8 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(obj_3, 0x10, static_cast<u32>(val_8));
        u32 val_9 = detail::readField<u32>(this, 0x24);
        detail::writeField<u32>(obj_3, 0x14, static_cast<u32>(val_9));
        u32 val_10 = detail::readField<u32>(this, 0x28);
        detail::writeField<u32>(obj_3, 0x18, static_cast<u32>(val_10));
        return;
    } else {
        detail::writeGlobal<u32>(0x1049054cu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10490550u, static_cast<u32>(0x101b38b0u));
        u32 res_11 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10490550u));
        if (res_11 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        void* obj_12 = botw::abi::call<void*>(0x02c02cf8u, detail::ptrOf(mActor));
        u32 val_13 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(obj_12, 0x0, static_cast<u32>(val_13));
        u32 val_14 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(obj_12, 0x4, static_cast<u32>(val_14));
        u32 val_15 = detail::readField<u32>(this, 0x18);
        detail::writeField<u32>(obj_12, 0x8, static_cast<u32>(val_15));
        u32 val_16 = detail::readField<u32>(this, 0x1c);
        detail::writeField<u32>(obj_12, 0xc, static_cast<u32>(val_16));
        u32 val_17 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(obj_12, 0x10, static_cast<u32>(val_17));
        u32 val_18 = detail::readField<u32>(this, 0x24);
        detail::writeField<u32>(obj_12, 0x14, static_cast<u32>(val_18));
        u32 val_19 = detail::readField<u32>(this, 0x28);
        detail::writeField<u32>(obj_12, 0x18, static_cast<u32>(val_19));
        return;
    }
}

void CameraEdit::loadParams_() {
    loadStaticStrOrDefault(this, &mNormal_s, 0x101b396cu, 0x101b38e8u);
    loadStaticStrOrDefault(this, &mLockOn_s, 0x101b3974u, 0x101b38f8u);
    loadStaticStrOrDefault(this, &mWall_s, 0x101b397cu, 0x101b38c0u);
    loadStaticStrOrDefault(this, &mNormalSubject_s, 0x101b3984u, 0x101b3950u);
    loadStaticStrOrDefault(this, &mBow_s, 0x101b3968u, 0x101b38ccu);
    loadStaticStrOrDefault(this, &mBowSquat_s, 0x101b39a0u, 0x101b3908u);
    loadStaticStrOrDefault(this, &mBowLockOn_s, 0x101b3994u, 0x101b392cu);

    const char* name_cstr = botw::abi::call<const char*>(0x030ea5e4u, this);
    botw::GuestLocal<sead::SafeString> name_str(name_cstr);
    botw::GuestLocal<sead::SafeString> cmp_str(
        static_cast<const char*>(detail::readGlobalPtr(0x10216550u)));

    detail::vcallAt<void>(&*name_str, 0x04, 0x1c);
    detail::vcallAt<void>(&*name_str, 0x04, 0x1c);
    detail::vcallAt<void>(&*cmp_str, 0x04, 0x1c);

    const char* lhs = detail::ptrOf(name_str->mStringTop);
    const char* rhs = detail::ptrOf(cmp_str->mStringTop);
    bool equal = (lhs == rhs);
    if (!equal) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(lhs[i]);
            const u8 c2 = static_cast<u8>(rhs[i]);
            if (c1 != c2)
                return;
            if (c1 == nul) {
                equal = true;
                break;
            }
        }
    }
    if (!equal)
        return;

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr)
        return;

    if (detail::readGlobal<u32>(0x1049054cu) == 0u) {
        detail::writeGlobal<u32>(0x1049054cu, 1u);
        detail::writeGlobal<u32>(0x10490550u, 0x101b38b0u);
    }
    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10490550u)) == 0u)
        return;

    auto* dst = botw::abi::call<CameraEditParamBlock*>(0x02c02cf0u, actor);
    dst->mNormal = mNormal_s;
    dst->mLockOn = mLockOn_s;
    dst->mWall = mWall_s;
    dst->mNormalSubject = mNormalSubject_s;
    dst->mBow = mBow_s;
    dst->mBowSquat = mBowSquat_s;
    dst->mBowLockOn = mBowLockOn_s;
}

BOTW_EXPORT(0x02b9fa58, &CameraEdit::enter_);
BOTW_EXPORT(0x02b9fb20, &CameraEdit::loadParams_);
BOTW_EXPORT(0x02b9ff2c, &CameraEdit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ba0028, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
