#include "Game/Actor/AI/aiCollaborationShootingStarRoot.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    virtualCall<void>(lhs, 0x04u, 2u);
    virtualCall<void>(lhs, 0x04u, 2u);
    const char* lhs_str = rawPtr(lhs->mStringTop);
    virtualCall<void>(rhs, 0x04u, 2u);
    const char* rhs_str = rawPtr(rhs->mStringTop);
    if (lhs_str == rhs_str)
        return true;
    const u8 terminator = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ch_a = static_cast<u8>(lhs_str[i]);
        const u8 ch_b = static_cast<u8>(rhs_str[i]);
        if (ch_a != ch_b)
            return false;
        if (ch_a == terminator)
            return true;
    }
    return false;
}

} // namespace

void CollaborationShootingStarRoot::calc_() {
    if (vcallSelf<bool, 0x2cu>(this) || vcallSelf<bool, 0x24u>(this))
        return;

    void* star_info = botw::abi::call<void*>(0x03638aacu, &mStarIdHash24);
    const auto* active_id = botw::abi::call<const sead::SafeString*>(0x03638e64u);
    const auto* expected_id = botw::abi::call<const sead::SafeString*>(0x0338c620u);
    if (!safeStringsEqual(expected_id, active_id)) {
        if (star_info != nullptr)
            botw::abi::call<void>(0x036399dcu, star_info);
        botw::abi::call<void>(0x0254fa04u, this);
        return;
    }

    const void* actor = rawPtr(mActor);
    const u32 pos_x_bits = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
    const u32 pos_y_bits = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
    const u32 pos_z_bits = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
    const f32 pos_x = std::bit_cast<f32>(pos_x_bits);
    const f32 pos_z = std::bit_cast<f32>(pos_z_bits);
    const f32 min_coord = static_cast<f32>(botw::global_at<be<f32>, 0x100dd058u>());
    const f32 max_coord = static_cast<f32>(botw::global_at<be<f32>, 0x100dd05cu>());
    if (pos_x < min_coord || pos_x > max_coord || pos_z < min_coord || pos_z > max_coord) {
        if (star_info != nullptr)
            botw::abi::call<void>(0x036399dcu, star_info);
        botw::abi::call<void>(0x0254fa04u, this);
    }

    if (star_info != nullptr) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100dd070u>("WaitDrop"))) {
            if (botw::abi::call<u32>(0x03639898u, star_info, 2u) == 0u) {
                botw::abi::call<void>(0x036399dcu, star_info);
                botw::abi::call<void>(0x0254fa04u, this);
            }
            if (fieldAt<u8>(star_info, 0x64u) == 0u) {
                botw::abi::call<void>(0x036399dcu, star_info);
                botw::abi::call<void>(0x0254fa04u, this);
            }
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x100dd060u>("Fall"))) {
        if (!aiIsChildFinished(child)) {
            if (star_info != nullptr)
                botw::abi::call<void>(0x036399dcu, star_info);
            botw::abi::call<void>(0x0254fa04u, this);
            return;
        }
        botw::GuestLocal<LocalStorage<0x30u>> mtx{};
        detail::copyWords(mtx.ptr(), detail::globalPtr(0x10549860u), 12u);
        detail::writeField<u32>(mtx.ptr(), 0x0c, pos_x_bits);
        detail::writeField<u32>(mtx.ptr(), 0x1c, pos_y_bits);
        detail::writeField<u32>(mtx.ptr(), 0x2c, pos_z_bits);
        botw::abi::call<void>(0x0383e968u, rawPtr(mActor), rodataStr<0x100dd084u>("StarLight"), 2u,
                              mEffectHandle);
        botw::abi::call<void>(0x0383f49cu, mEffectHandle, mtx.ptr());
        aiChangeChildRaw(this, rodataStr<0x100dd070u>("WaitDrop"), nullptr);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100dd070u>("WaitDrop")))
        botw::abi::call<void>(0x0254fa04u, this);
}

void CollaborationShootingStarRoot::loadParams_() {
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100dd094u>("CollaboShootingStarId"));
    botw::abi::call<void>(0x030ea11cu, this, &mStarIdPtr20, key.ptr());
    sead::SafeString* s = rawPtr(mStarIdPtr20);
    virtualCall<void>(s, 0x4u, 2);
    botw::GuestLocal<sead::SafeString> tmp(s->cstr());
    botw::abi::call<void>(0x030b0cb8u, &mStarIdStr28, tmp.ptr());
    virtualCall<void>(tmp.ptr(), 0x4u, 2);
    mStarIdHash24 = botw::abi::call<u32>(0x030c5d30u, tmp->cstr());
}

bool CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8c8u, 0x1048b8ccu, 0x100dd024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dd014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dd004u>>(type);
}

BOTW_EXPORT(0x0254f9a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254fb54, &CollaborationShootingStarRoot::calc_);
BOTW_EXPORT(0x0254fee0, &CollaborationShootingStarRoot::loadParams_);
BOTW_EXPORT(0x02550204, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02550240, &aiPostLeave);
BOTW_EXPORT(0x0255024c, &CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
