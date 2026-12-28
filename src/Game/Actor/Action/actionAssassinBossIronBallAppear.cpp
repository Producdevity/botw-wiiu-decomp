// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAppear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AssassinBossIronBallAppear::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mCreateDist_s, "CreateDist");
    getStaticParam(&mBackDist_s, "BackDist");
    getStaticParam(&mTopOffsetY_s, "TopOffsetY");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mUDLimit_s, "UDLimit");
}

bool AssassinBossIronBallAppear::init_(sead::Heap* heap) {
    const s32 num = static_cast<s32>(*detail::ptrOf(mIronBallNum_s));
    if (num > 0) {
        sead::Heap* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap =
                botw::abi::call<sead::Heap*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        u8* buf = detail::vcallAt<u8*>(alloc_heap, 0x0c, 0x34,
                                       static_cast<s32>(static_cast<u32>(num) * 0x5cu), 4);
        if (buf != nullptr) {
            for (s32 i = 0; i < num; ++i) {
                u8* elem = buf + static_cast<u32>(i) * 0x5cu;
                detail::writeField<u32>(elem, 0x00, 0u);
                detail::writeField<u32>(elem, 0x04, 0x08000037u);
                detail::writeField<u8>(elem, 0x08, 0u);
                detail::writeField<u32>(elem, 0x0c, 0x1001dcc0u);
                u8* sub = elem + 0x10u;
                botw::abi::call<void>(0x0378dca0u, sub);
                botw::abi::call<void>(0x0378dca0u, sub + 0x0cu);
                detail::writeField<u32>(sub, 0x18, detail::readGlobal<u32>(0x10549dd0u));
                detail::writeField<u32>(sub, 0x1c, detail::readGlobal<u32>(0x10549dd4u));
                detail::writeField<u32>(sub, 0x20, detail::readGlobal<u32>(0x10549dd8u));
                detail::writeField<u32>(sub, 0x3c, 0u);
                detail::writeField<u32>(sub, 0x40, 0u);
                detail::writeField<u32>(sub, 0x44, 0u);
                detail::writeField<u32>(sub, 0x48, 0u);
            }
            mIronBalls.mSize = num;
            mIronBalls.mBuffer = buf;
        }
    }
    if (detail::ptrOf(mIronBalls.mBuffer) == nullptr)
        return false;

    const s32 flag_num = static_cast<s32>(*detail::ptrOf(mIronBallNum_s));
    if (flag_num > 0) {
        sead::Heap* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap =
                botw::abi::call<sead::Heap*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        be<u8>* flags_buf = detail::vcallAt<be<u8>*>(alloc_heap, 0x0c, 0x34, flag_num, 4);
        if (flags_buf != nullptr) {
            mSpawnedFlags.mSize = flag_num;
            mSpawnedFlags.mBuffer = flags_buf;
        }
    }
    if (detail::ptrOf(mSpawnedFlags.mBuffer) == nullptr)
        return false;

    if (botw::global_at<be<u32>, 0x104867bcu>() == 0u) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1001dd08u;
    }

    void* actor = detail::ptrOf(mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104867b8u>()) != 0u) {
        if (static_cast<s32>(*detail::ptrOf(mIronBallNum_s)) > 0) {
            botw::GuestLocal<sead::FixedSafeString<0x20>> name_buf(0x10263950u);
#if BOTW_GUEST_LAYOUT
            name_buf->mVtable = gptr<const void>::from_raw(0x1001dc60u);
#endif
            for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mIronBallNum_s)); ++i) {
                mIronBallPartsName_s.callAssureTermination();
                botw::abi::call<void>(0x030b0e10u, name_buf.ptr(), detail::globalPtr(0x1001dd20u),
                                      mIronBallPartsName_s.cstr(), i);
                botw::abi::call<void>(0x03126af4u, reinterpret_cast<u8*>(actor) + 0xbf0u,
                                      name_buf.ptr(), heap);
            }
        }
    }

    const s32 final_num = static_cast<s32>(*detail::ptrOf(mIronBallNum_s));
    for (s32 i = 0; i < final_num; ++i) {
        u8* base = detail::ptrOf(mIronBalls.mBuffer);
        const u32 sz = static_cast<u32>(static_cast<s32>(mIronBalls.mSize));
        u8* elem = (static_cast<u32>(i) < sz) ? (base + static_cast<u32>(i) * 0x5cu) : base;
        if (actor != nullptr) {
            detail::writePtr(elem, 0x00, reinterpret_cast<u8*>(actor) + 0x3d4u);
        } else {
            detail::writeField<u32>(elem, 0x00, 0x3d4u);
        }
    }
    return true;
}

void AssassinBossIronBallAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = mSpawnedFlags.mSize;
    for (s32 i = 0; i < count; ++i)
        detail::ptrOf(mSpawnedFlags.mBuffer)[i] = 0;
    mSpawnCount = 0;
    mFlags.set(Flag_Changeable);
}

void AssassinBossIronBallAppear::leave_() {}

bool AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487720u, 0x1048771cu, 0x1001dcd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001dc20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dc10u>>(type);
}

BOTW_EXPORT(0x020eddd0, &AssassinBossIronBallAppear::init_);
BOTW_EXPORT(0x020eea84, &AssassinBossIronBallAppear::loadParams_);

BOTW_EXPORT(0x020ee19c, &AssassinBossIronBallAppear::enter_);
BOTW_EXPORT(0x020eea80, &AssassinBossIronBallAppear::leave_);
BOTW_EXPORT(0x020ef0b8, &AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
