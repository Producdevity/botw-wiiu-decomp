#include "Game/Actor/AI/aiEnemyFortressWait.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace {

struct FortressSpawnPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(FortressSpawnPack, 0xcc);

void spawnEatItem(EnemyFortressWait* self, sead::SafeString& item_name, be<u32>* sub2c0) {
    botw::GuestLocal<FortressSpawnPack> pack{};
    pack->header0 = 0u;
    pack->tailC8 = 0x100eb37cu;
    botw::abi::call<void>(0x031f9818u, pack->body);

    void* cur_actor = rawPtr(self->mActor);
    botw::GuestLocal<sead::Vector3f> vec{};
    uking::actor::detail::writeField<u32>(vec.ptr(), 0x0,
                                          uking::actor::detail::readField<u32>(cur_actor, 0x204));
    uking::actor::detail::writeField<u32>(vec.ptr(), 0x4,
                                          uking::actor::detail::readField<u32>(cur_actor, 0x214));
    uking::actor::detail::writeField<u32>(vec.ptr(), 0x8,
                                          uking::actor::detail::readField<u32>(cur_actor, 0x224));

    botw::GuestLocal<sead::SafeString> key_pos(botw::global_ptr_at<const char, 0x100eb390u>());
    botw::abi::call<void>(0x031f9870u, pack->body, vec.ptr(), key_pos.ptr(), 0xcu, 4u);

    botw::abi::call<void>(0x020227f0u, vec.ptr(),
                          uking::actor::detail::fieldPtr<u8>(rawPtr(self->mActor), 0x1f8));

    botw::GuestLocal<sead::SafeString> key_rot(botw::global_ptr_at<const char, 0x100eb393u>());
    botw::abi::call<void>(0x031f9870u, pack->body, vec.ptr(), key_rot.ptr(), 0xcu, 4u);

    botw::GuestLocal<u8> flag_val(1u);
    botw::GuestLocal<sead::SafeString> key_flag(botw::global_ptr_at<const char, 0x100eb38cu>());
    botw::abi::call<void>(0x031f9870u, pack->body, flag_val.ptr(), key_flag.ptr(), 1u, 3u);

    item_name.callAssureTermination();
    void* mgr = botw::global_at<gptr<u8>, 0x1047c2b8u>();
    void* ctx = botw::global_at<gptr<u8>, 0x10463f6cu>();
    void* ctx_10 = uking::actor::detail::readPtr<u8>(ctx, 0x10);
    botw::abi::call<void>(0x037b5e8cu, mgr, item_name.cstr(), ctx_10, sub2c0, pack.ptr(), 0u, 1u);
}

} // namespace

bool EnemyFortressWait::init_(sead::Heap* heap) {
    if (!ActionBase::init_(heap))
        return false;
    if (botw::abi::call<u32>(0x025afe40u, mSub3c, heap) == 0u)
        return false;

    const u8 empty_ch = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(*mEatItemName_m.cstr()) != empty_ch) {
        spawnEatItem(this, mEatItemName_m, &mSub2c0);
    } else {
        s32 rate = static_cast<s32>(*rawPtr(mEatPer_s));
        const s32 fortress_rate = static_cast<s32>(*rawPtr(mFortressEatPer_m));
        if (fortress_rate >= 0)
            rate = fortress_rate;
        if (static_cast<u8>(*mEatItemName_s.cstr()) != empty_ch) {
            const u32 roll = uking::actor::globalRandom()->getU32(100u);
            if (static_cast<s32>(roll) < rate)
                spawnEatItem(this, mEatItemName_s, &mSub2c0);
        }
    }
    mFlag2c8 = 0u;
    mFlag2c9 = 0u;
    return true;
}

void EnemyFortressWait::calc_() {
    if (botw::abi::call<u32>(0x0378c7b0u, &mSub2c0) != 0u)
        botw::abi::call<void>(0x0378c840u, &mSub2c0);

    auto is_special_child = [this]() -> bool {
        botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x100eb3b0u>());
        return botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u;
    };

    if (is_special_child()) {
        mFlags2b8 |= 0x20u;
        void* actor_sub = botw::abi::call<void*>(0x0378af4cu, rawPtr(mActor));
        const auto* type_info =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100eb35cu>::get();
        if (actor_sub != nullptr && virtualCall<u32>(actor_sub, 0xe8u, 0u, type_info) != 0u) {
            if (void* comp = botw::abi::call<void*>(0x0294f338u, rawPtr(mActor)))
                botw::abi::call<void>(0x02498b34u, comp, actor_sub, 0x100u);
        }
    } else {
        mFlags2b8 &= static_cast<u8>(~0x20u);
    }

    botw::abi::call<void>(0x025b0038u, mSub3c);
    botw::abi::call<void>(0x0378dc60u, mLink294, rawPtr(mTargetActor_d));

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (mFlag2c9 == 0u)
            mFlags2b8 &= static_cast<u8>(~0x08u);
        else
            mFlags2b8 |= 0x08u;

        const u32 mode = botw::abi::call<u32>(0x025b08c0u, mSub3c);
        if (mode == 2u) {
            botw::abi::call<void>(0x025fec54u, this, 0u);
            return;
        }
        if (mode == 1u) {
            botw::abi::call<void>(0x025ae7a4u, this);
            return;
        }
        if (is_special_child()) {
            botw::abi::call<void>(0x025fec54u, this, 0u);
            return;
        }
    } else if (aiIsChildChangeable(child)) {
        const u32 mode = botw::abi::call<u32>(0x025b16a4u, mSub3c);
        if (mode == 2u) {
            if (!is_special_child()) {
                if (botw::abi::call<u32>(0x025ff30cu, this) == 0u ||
                    (mSub2c0 == 0u && mSub2c4 == 0u &&
                     botw::abi::call<u32>(0x0378c788u, &mSub2c0) == 0u)) {
                    botw::abi::call<void>(0x025fec54u, this, 0u);
                    return;
                }
                botw::abi::call<void>(0x025ae5d0u, this);
            }
        } else if (mode == 3u) {
            if (!is_special_child() && botw::abi::call<u32>(0x025ff30cu, this) != 0u &&
                (mSub2c0 != 0u || mSub2c4 != 0u ||
                 botw::abi::call<u32>(0x0378c788u, &mSub2c0) != 0u)) {
                botw::abi::call<void>(0x025ae5d0u, this);
                return;
            }
        } else {
            botw::abi::call<void>(0x025ae7a4u, this);
        }
    }

    if (!is_special_child() && (mFlags2b8 & 1u) == 0u)
        EnemyWaitViewItem::calc_();
}

bool EnemyFortressWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bce8u, 0x1048bcecu, 0x100eb36cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bce0u, 0x1048bce4u, 0x100eb34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eb33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eb32cu>>(type);
}

BOTW_EXPORT(0x025ae304, &EnemyFortressWait::init_);
BOTW_EXPORT(0x025ae80c, &EnemyFortressWait::calc_);
BOTW_EXPORT(0x025aee78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025aef30, &EnemyFortressWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
