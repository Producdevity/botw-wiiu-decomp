// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBombExplode.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BombExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a68u, 0x10487a6cu, 0x10026cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10026cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026ca0u>>(type);
}

void BombExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x20u);

    actor = detail::ptrOf(mActor);
    if (void* main_body = detail::readPtr(actor, 0xf4)) {
        botw::GuestLocal<be<u32>> layer_a(19u);
        botw::GuestLocal<be<u32>> layer_b(15u);
        botw::abi::call<void>(0x03487618u, main_body, layer_a.ptr(), layer_b.ptr());
        botw::abi::call<void>(0x03489294u, main_body, 2u);
        const f32 c_6d40 = static_cast<f32>(botw::global_at<be<f32>, 0x10026d40u>());
        botw::abi::call<void>(0x03489708u, main_body, detail::globalPtr(0x10549dd0u), c_6d40);
        botw::abi::call<void>(0x03489868u, main_body, detail::globalPtr(0x10549dd0u), c_6d40);
        actor = detail::ptrOf(mActor);
    }

    const u32 body_tag1 = botw::abi::call<u32>(0x02c19610u);
    if (void* list1 =
            botw::abi::call<void*>(0x034bcbbcu, detail::readPtr(actor, 0x3a0), body_tag1)) {
        const s32 count = detail::readField<s32>(list1, 0x0c);
        if (count > 0) {
            u32 idx = 0u;
            for (s32 rem = count; rem != 0; --rem, ++idx) {
                const u32 cur_count = detail::readField<u32>(list1, 0x0c);
                void* entry = nullptr;
                if (idx < cur_count) {
                    entry =
                        detail::readPtr(detail::readPtr(list1, 0x14), static_cast<s32>(idx * 4u));
                }
                if (void* sub = detail::readPtr(entry, 0x64)) {
                    detail::writeField<u32>(sub, 0x0c, 0u);
                    detail::writeField<u32>(sub, 0x10, 0u);
                }
            }
        }
    }

    botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
    const f32 c_6d04 = static_cast<f32>(botw::global_at<be<f32>, 0x10026d04u>());
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10026d58u), 0u, 0u, 0u, c_6d04);

    const f32 timer = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mField20_s)));
    mTimer = timer;
    mField14 = timer;
    mField18 = c_6d04;

    actor = detail::ptrOf(mActor);
    const u32 body_tag2 = botw::abi::call<u32>(0x02c1960cu);
    if (void* list2 =
            botw::abi::call<void*>(0x034bcbbcu, detail::readPtr(actor, 0x3a0), body_tag2)) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10026d60u));
        const s32 idx = botw::abi::call<s32>(0x034a9908u, list2, key.ptr());
        if (idx >= 0) {
            void* body = nullptr;
            if (static_cast<u32>(idx) < detail::readField<u32>(list2, 0x0c)) {
                body = detail::readPtr(detail::readPtr(list2, 0x14), idx * 4);
            }
            if (detail::readGlobal<u32>(0x1048659cu) == 0u) {
                detail::writeGlobal<u32>(0x1048659cu, 1u);
                detail::writeGlobal<u32>(0x10487208u, 0x10026cf0u);
            }
            if (body != nullptr &&
                detail::vcallAt<u32>(body, 0x0c, 0x14, detail::globalPtr(0x10487208u)) == 0u) {
                body = nullptr;
            }
            mAttackBody = body;
            if (body != nullptr) {
                const u32 atk_id = botw::abi::call<u32>(0x02c199c0u, detail::ptrOf(mActor));
                auto get_gparam_entry = [this]() -> const void* {
                    const void* gp =
                        detail::readPtr(detail::readPtr(detail::ptrOf(mActor), 0x39c), 0x78);
                    const u32 count = detail::readField<u32>(gp, 0x240);
                    const void* arr = detail::readPtr(gp, 0x244);
                    if (count > 8u)
                        arr = detail::fieldPtr(arr, 0x20);
                    return detail::readPtr(arr, 0x0);
                };
                const u32 val_2c = detail::readField<u32>(get_gparam_entry(), 0x2c);
                const u32 val_3c = detail::readField<u32>(get_gparam_entry(), 0x3c);
                const u32 val_6c = detail::readField<u32>(get_gparam_entry(), 0x6c);
                const u32 val_c8 = detail::readField<u32>(get_gparam_entry(), 0xc8);
                botw::abi::call<void>(0x02c14f90u, atk_id, 16u, 4u, val_2c, val_3c, val_6c, 30u,
                                      0xffffffffu, 1u, 1u, val_c8,
                                      static_cast<f32>(botw::global_at<be<f32>, 0x10026d50u>()));

                body = detail::ptrOf(mAttackBody);
                const f32 max_r = botw::abi::call<f32>(0x034aa798u, body);
                mMaxRadius = max_r;
                const s32 frames = static_cast<s32>(*detail::ptrOf(mField1c_s));
                mRadiusSpeed = frames != 0 ? (max_r / static_cast<f32>(frames)) : max_r;

                botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mAttackBody),
                                      detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 1u);
                const f32 init_r = static_cast<f32>(botw::global_at<be<f32>, 0x10026d54u>());
                mRadius = init_r;
                botw::abi::call<void>(0x034aa718u, detail::ptrOf(mAttackBody), init_r);
                botw::abi::call<void>(0x02c199ecu, detail::ptrOf(mAttackBody), 0u);
            }
        }
    }

    botw::abi::call<void>(0x0379c1b4u, detail::ptrOf(mActor), 0x20u, 1u);
}

void BombExplode::calc_() {
    constexpr u32 kUpdateTimer = 0x037924b4u;
    constexpr u32 kDisableBody = 0x02c19bfcu;
    constexpr u32 kIsAlive = 0x0378af6cu;
    constexpr u32 kDeleteLater = 0x0378b1f0u;
    constexpr u32 kGetCoreId = 0x020077c4u;
    constexpr u32 kChase = 0x02034490u;
    constexpr u32 kSetSphereRadius = 0x034aa718u;
    constexpr s32 kStopMoving = 0x35c;
    if (detail::ptrOf(mAttackBody) == nullptr) {
        detail::setFailed(this);
        return;
    }
    detail::vcallAt<void>(detail::ptrOf(mActor), actor::ActorView::kVtableOffset, kStopMoving);
    if (!(mTimer > std::numeric_limits<f32>::epsilon())) {
        if (auto* body = detail::ptrOf(mAttackBody))
            botw::abi::call<void>(kDisableBody, body);
        if (auto* actor = detail::ptrOf(mActor)) {
            detail::setFinished(this);
            if (botw::abi::call<u32>(kIsAlive, actor) != 0u)
                botw::abi::call<void>(kDeleteLater, actor, 0);
        }
        return;
    }
    botw::abi::call<void>(kUpdateTimer, &mTimer);
    const f32 speed = mRadiusSpeed;
    const f32 delta = actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
    botw::abi::call<void>(kChase, &mRadius, static_cast<f32>(mMaxRadius), speed * delta);
    botw::abi::call<void>(kSetSphereRadius, detail::ptrOf(mAttackBody), static_cast<f32>(mRadius));
}

BOTW_EXPORT(0x0211d5c0, &BombExplode::enter_);
BOTW_EXPORT(0x0211dc90, &BombExplode::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211dd8c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0211d9d4, &BombExplode::calc_);

} // namespace uking::action
