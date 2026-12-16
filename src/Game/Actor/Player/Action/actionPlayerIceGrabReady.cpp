// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIceGrabReady.h"

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct IceGrabMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(IceGrabMatrix34, 0x30);

struct IceGrabSpawnBuf {
    be<u32> mFlag{};
    u8 mPack[0xc4]{};
    gptr<void> mPackVtbl{};
};
BOTW_CHECK_OFFSET(IceGrabSpawnBuf, mPack, 0x04);
BOTW_CHECK_OFFSET(IceGrabSpawnBuf, mPackVtbl, 0xc8);

struct IceGrabSubMgrView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> mField10{};
};
BOTW_CHECK_OFFSET(IceGrabSubMgrView, mField10, 0x10);

struct IceGrabParamEntry {
    BOTW_PAD(0x00, 0x2c);
    be<u32> mField2c{};
};
BOTW_CHECK_OFFSET(IceGrabParamEntry, mField2c, 0x2c);

struct IceGrabSub78View {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount{};
    gptr<gptr<IceGrabParamEntry>> mEntries{};
};
BOTW_CHECK_OFFSET(IceGrabSub78View, mCount, 0x240);
BOTW_CHECK_OFFSET(IceGrabSub78View, mEntries, 0x244);

struct IceGrabSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<IceGrabSub78View> mSub78{};
};
BOTW_CHECK_OFFSET(IceGrabSub39cView, mSub78, 0x78);

struct IceGrabActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody{};
    BOTW_PAD(0xf8, 0x394 - 0xf8);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x04);
    gptr<IceGrabSub39cView> mSub39c{};
    BOTW_PAD(0x3a0, 0x3d8 - 0x3a0);
    gptr<void> mTransceiverId{};
    BOTW_PAD(0x3dc, 0x8dc - 0x3dc);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x901 - 0x8e0);
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x1238 - 0x902);
    sead::Vector3f mPos{};
    BOTW_PAD(0x1244, 0x12a8 - 0x1244);
    be<u8> mSkipFrame{};
    BOTW_PAD(0x12a9, 0x1568 - 0x12a9);
    IceGrabMatrix34 mMtx1568{};
    BOTW_PAD(0x1598, 0x1b20 - 0x1598);
    be<f32> mField1b20{};
    be<f32> mField1b24{};
};
BOTW_CHECK_OFFSET(IceGrabActorView, mBody, 0xf4);
BOTW_CHECK_OFFSET(IceGrabActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(IceGrabActorView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(IceGrabActorView, mTransceiverId, 0x3d8);
BOTW_CHECK_OFFSET(IceGrabActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(IceGrabActorView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(IceGrabActorView, mPos, 0x1238);
BOTW_CHECK_OFFSET(IceGrabActorView, mSkipFrame, 0x12a8);
BOTW_CHECK_OFFSET(IceGrabActorView, mMtx1568, 0x1568);
BOTW_CHECK_OFFSET(IceGrabActorView, mField1b20, 0x1b20);
BOTW_CHECK_OFFSET(IceGrabActorView, mField1b24, 0x1b24);

} // namespace

bool PlayerIceGrabReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff68u, 0x10491008u, 0x101d1c10u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d1bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1bb0u>>(type);
}

void PlayerIceGrabReady::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x21u;
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x724, 0u);

    if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);
        player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
        player->mSkipFrame = 1;
    } else {
        player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
        player->mSkipFrame = 0;
    }

    if (detail::ptrOf(mProcLink.mPtr) != nullptr || static_cast<u8>(mProcLink.mFlag) != 0)
        botw::abi::call<void>(0x0378c734u, &mProcLink);

    botw::GuestLocal<IceGrabSpawnBuf> spawn_buf{};
    spawn_buf->mFlag = 0u;
    spawn_buf->mPackVtbl = detail::globalPtr(0x101d1bf0u);
    botw::abi::call<void>(0x031f9818u, spawn_buf->mPack);

    player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
    const f32 pos_x = static_cast<f32>(player->mPos.x);
    const f32 pos_y = static_cast<f32>(player->mPos.y) + detail::readGlobal<f32>(0x101d1c20u);
    const f32 pos_z = static_cast<f32>(player->mPos.z);

    botw::GuestLocal<IceGrabMatrix34> mtx{};
    *mtx = player->mMtx1568;
    mtx->m[0][3] = pos_x;
    mtx->m[1][3] = pos_y;
    mtx->m[2][3] = pos_z;

    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d1c24u)));
    botw::abi::call<void>(0x031f9870u, spawn_buf->mPack, mtx.ptr(), key.ptr(), 48u, 7u);

    const auto* sub_mgr = detail::readGlobalPtr<IceGrabSubMgrView>(0x10463f6cu);
    botw::abi::call<void>(0x037b5e8cu, detail::readGlobalPtr(0x1047c2b8u),
                          detail::globalPtr(0x101d1c28u), detail::ptrOf(sub_mgr->mField10),
                          &mProcLink, spawn_buf.ptr(), 0u, 1u);
}

void PlayerIceGrabReady::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    auto* player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mSkipFrame) != 0) {
        player->mSkipFrame = 0;
        return;
    }

    auto* grabbed = botw::abi::call<IceGrabActorView*>(0x0378af4cu, detail::ptrOf(mActor));
    if (grabbed != nullptr) {
        player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
        if (static_cast<u8>(player->mFlag901) == 0) {
            player->mFlag901 = 1;
            const f32 val0 = detail::vcallAt<f32>(grabbed, 0xe8, 0x134);
            player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
            player->mField1b20 = val0;
            if (void* body = detail::ptrOf(grabbed->mBody); body != nullptr) {
                const f32 val1 = detail::vcallAt<f32>(body, 0x0c, 0x24);
                player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
                player->mField1b24 = val1;
            }
            player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 25u, 0u,
                                  static_cast<f32>(player->mField1b20));

            auto* sub78 = detail::ptrOf(detail::ptrOf(grabbed->mSub39c)->mSub78);
            const u32 idx = (static_cast<u32>(sub78->mCount) > 30u) ? 30u : 0u;
            const auto* entry = detail::ptrOf(detail::ptrOf(sub78->mEntries)[idx]);
            player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x0370ee34u, detail::ptrOf(player->mSub394), 49u,
                                  &entry->mField2c, 0u);

            player = reinterpret_cast<IceGrabActorView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 17u, 0u,
                                  detail::readGlobal<f32>(0x101d1c34u));
            botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d1c3cu), 0u,
                                  detail::readGlobal<f32>(0x101d1c38u));
            botw::abi::call<void>(0x0378c980u, &mProcLink);
            botw::abi::call<void>(0x029517e8u, detail::ptrOf(mActor), grabbed, 0u);
            botw::abi::call<void>(0x02951a88u, grabbed);

            botw::GuestLocal<be<u32>> msg_type(0x03000011u);
            botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor),
                                  detail::ptrOf(grabbed->mTransceiverId), msg_type.ptr(), 0u, 1u);
        }
        detail::setFinished(this);
        return;
    }

    if (botw::abi::call<u32>(0x0378c788u, &mProcLink) != 0u) {
        void* obj = botw::abi::call<void*>(0x0378c87cu, &mProcLink);
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x101d1be0u);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
            botw::abi::call<void>(0x0378b094u, obj, detail::ptrOf(mActor), 0u);
        }
    }
}

BOTW_EXPORT(0x02ca0ee8, &PlayerIceGrabReady::enter_);
BOTW_EXPORT(0x02ca10b0, &PlayerIceGrabReady::calc_);
BOTW_EXPORT(0x02ca15cc, &PlayerIceGrabReady::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
