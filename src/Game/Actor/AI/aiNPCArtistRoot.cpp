#include "Game/Actor/AI/aiNPCArtistRoot.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isNpcNameEqual(const void* npc, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> check_name(sead::SafeString::fromGuestAddr(str_addr));
    return reinterpret_cast<const sead::SafeString*>(detail::fieldPtr(npc, 0xb64))
        ->isEqual(*check_name);
}

} // namespace

void NPCArtistRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, this, params);
    void* const actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x54) != 1u)
        return;

    const void* const npc = detail::readPtr(this, 0x230);
    const bool is_match = npc != nullptr && isNpcNameEqual(npc, 0x1012d0b8u);

    const u32 cond = botw::abi::call<u32>(0x02b40030u, 1u);
    const u32 val_a8 = detail::readGlobal<u32>(0x1012d0a8u);
    if (cond == 0u || is_match) {
        const u32 val_ac = detail::readGlobal<u32>(0x1012d0acu);
        const u32 val_a4 = detail::readGlobal<u32>(0x1012d0a4u);
        detail::writeField<u32>(this, 0x22c, val_a8);
        detail::writeField<u8>(this, 0x21c, 0u);
        detail::writeField<u32>(this, 0x224, val_ac);
        detail::writeField<u32>(this, 0x228, val_ac);
        detail::writeField<u32>(this, 0x220, val_a4);
        botw::abi::call<void>(0x0278bae8u, this, 0u);
    } else {
        const u32 val_b4 = detail::readGlobal<u32>(0x1012d0b4u);
        const u32 val_b0 = detail::readGlobal<u32>(0x1012d0b0u);
        detail::writeField<u32>(this, 0x22c, val_a8);
        detail::writeField<u8>(this, 0x21c, 1u);
        detail::writeField<u32>(this, 0x220, val_b4);
        detail::writeField<u32>(this, 0x228, val_b0);
        detail::writeField<u32>(this, 0x224, val_b0);
        botw::abi::call<void>(0x0278bae8u, this, 1u);
    }
}

void NPCArtistRoot::calc_() {
    botw::abi::call<void>(0x027ba8d0u, this);

    botw::GuestLocal<sead::SafeString> child_key(sead::SafeString::fromGuestAddr(0x1012d0d0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, child_key.ptr()) == 0u)
        return;

    const void* const npc = detail::readPtr(this, 0x230);
    bool is_match = false;
    u32 bit19 = 0u;
    if (npc != nullptr) {
        is_match = isNpcNameEqual(npc, 0x1012d0c8u);
        bit19 = (detail::readField<u32>(detail::readPtr(this, 0x230), 0xb34) >> 19) & 1u;
    }

    void* const global_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const void* const slot =
        detail::fieldPtr(global_mgr, 0xc0 + (idx < 3u ? static_cast<s32>(idx * 4u) : 0));
    const f32 step =
        detail::readField<f32>(detail::readPtr(slot, 0), 0) / detail::readGlobal<f32>(0x1012d0c0u);

    const f32 scale = detail::vcallAt<f32>(detail::ptrOf(mActor), 0xe8, 0x45c);
    const u32 cond = botw::abi::call<u32>(0x02b40030u, 1u);

    const f32 min_val = detail::readGlobal<f32>(0x1012d0a4u);
    const f32 max_val = detail::readGlobal<f32>(0x1012d0b4u);
    const f32 timer_thresh = detail::readGlobal<f32>(0x1012d0c4u);

    if (detail::readField<u8>(this, 0x21c) == 0u) {
        if (cond != 0u && !is_match && bit19 == 0u) {
            const u32 val_ac = detail::readGlobal<u32>(0x1012d0acu);
            detail::writeField<u32>(this, 0x224, val_ac);
            detail::writeField<u32>(this, 0x22c, detail::readGlobal<u32>(0x1012d0a8u));
            detail::writeField<u32>(this, 0x228, val_ac);
            detail::writeField<u8>(this, 0x21c, 1u);
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x224));
        if (detail::readField<f32>(this, 0x224) > timer_thresh)
            return;

        f32 val = detail::readField<f32>(this, 0x220) - step;
        if (val < min_val) {
            val = min_val;
        } else if (val > max_val) {
            val = max_val;
        }
        detail::writeField<f32>(this, 0x220, val);
        if (val == min_val)
            botw::abi::call<void>(0x0278bae8u, this, 0u);
    } else {
        if (cond == 0u || is_match || bit19 != 0u) {
            const u32 val_b0 = detail::readGlobal<u32>(0x1012d0b0u);
            detail::writeField<u32>(this, 0x224, val_b0);
            detail::writeField<u32>(this, 0x22c, detail::readGlobal<u32>(0x1012d0a8u));
            detail::writeField<u32>(this, 0x228, val_b0);
            detail::writeField<u8>(this, 0x21c, 0u);
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x224));
        if (detail::readField<f32>(this, 0x224) > timer_thresh)
            return;

        f32 val = detail::readField<f32>(this, 0x220) + step;
        if (val < min_val) {
            val = min_val;
        } else if (val > max_val) {
            val = max_val;
        }
        detail::writeField<f32>(this, 0x220, val);
        if (val == max_val)
            botw::abi::call<void>(0x0278bae8u, this, 1u);
    }

    botw::abi::call<void>(0x0278bdecu, this, detail::readField<f32>(this, 0x220) * scale);
}

void NPCArtistRoot::leave_() {
    auto* actor = rawPtr(mActor);
    if (static_cast<u16>(rawPtr(actorView(actor)->mRootAi)->mField16) != 0u) {
        auto* parent = botw::abi::call<ksys::act::Actor*>(0x0378af4cu, actor);
        using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012d064u>;
        if (auto* target = dynamicCast<ActorType>(parent, 0xe8u)) {
            botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x03797a04u, target, 1u, 0u, 0u);
        }
    }
    botw::abi::call<void>(0x027bd778u, this);
}

bool NPCArtistRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdfcu, 0x1048ce00u, 0x1012d094u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012d054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d034u>>(type);
}

BOTW_EXPORT(0x0278bc54, &NPCArtistRoot::enter_);
BOTW_EXPORT(0x0278bfdc, &NPCArtistRoot::calc_);
BOTW_EXPORT(0x0278c3c0, &NPCArtistRoot::leave_);
BOTW_EXPORT(0x0278c5e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0278c624, &aiPostLeave);
BOTW_EXPORT(0x0278c638, &NPCArtistRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
