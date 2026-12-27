// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDragonIceRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using DragonIceRootTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048badcu, 0x1048bae0u, 0x100e2c90u>;
using DragonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e2c70u>;

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}
#endif

} // namespace

DragonIceRoot* DragonIceRoot::construct(DragonIceRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DragonIceRoot*>(kOperatorNew, 0x22cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02579030u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100e3498u);

    fieldAt<be<u32>>(self, 0x164u) = 0u;
    fieldAt<be<u32>>(self, 0x168u) = 0u;

    for (u32 off = 0x16cu; off <= 0x19cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x1a0u; off <= 0x1f0u; off += 8u)
        initSafeString(self, off);

    const u32 val_2e8c = static_cast<u32>(botw::global_at<be<u32>, 0x100e2e8cu>());
    const u32 val_2e90 = static_cast<u32>(botw::global_at<be<u32>, 0x100e2e90u>());
    fieldAt<be<u32>>(self, 0x1f8u) = 6u;
    fieldAt<be<u32>>(self, 0x1fcu) = 0u;
    fieldAt<be<u32>>(self, 0x200u) = val_2e8c;
    for (u32 off = 0x204u; off <= 0x210u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0x214u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x218u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x21cu) = val_2e8c;
    fieldAt<be<u32>>(self, 0x220u) = val_2e8c;
    fieldAt<be<u32>>(self, 0x224u) = val_2e90;
    fieldAt<be<u32>>(self, 0x228u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void DragonIceRoot::destroy(DragonIceRoot* self, u32 flags) {
    if (!self)
        return;
    void* buf = rawPtr(fieldAt<gptr<void>>(self, 0x168u));
    if (buf != nullptr) {
        s32 i = 0;
        s32 count = static_cast<s32>(fieldAt<be<s32>>(self, 0x164u));
        while (i < count) {
            u8* elem = static_cast<u8*>(buf) + static_cast<u32>(i) * 0x14u;
            if (elem != nullptr) {
                botw::abi::call<void>(0x0378da14u, elem + 8u);
                botw::abi::call<void>(0x0378c734u, elem);
                count = static_cast<s32>(fieldAt<be<s32>>(self, 0x164u));
                buf = rawPtr(fieldAt<gptr<void>>(self, 0x168u));
            }
            ++i;
        }
        void* heap_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046c8b0u>());
        void* heap = botw::abi::call<void*>(0x030a9eb8u, heap_mgr, buf);
        virtualCall<void>(heap, 0x0cu, 6u, rawPtr(fieldAt<gptr<void>>(self, 0x168u)));
        fieldAt<be<s32>>(self, 0x164u) = 0;
        fieldAt<gptr<void>>(self, 0x168u) = nullptr;
    }
    botw::abi::call<void>(0x0257937cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool DragonIceRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x02579490u, this, heap))
        return false;
    fieldAt<be<u32>>(this, 0x21cu) = static_cast<u32>(botw::global_at<be<u32>, 0x100e2e94u>());
    const s32 max_num = static_cast<s32>(*rawPtr(mGrudgeBulletMaxNum_s));
    if (max_num > 0) {
        if (heap == nullptr) {
            void* heap_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046c8b0u>());
            heap = botw::abi::call<sead::Heap*>(0x030aa1acu, heap_mgr);
        }
        u8* buf = virtualCall<u8*>(heap, 0x0cu, 5u, static_cast<u32>(max_num) * 0x14u, 4);
        if (buf != nullptr) {
            const s32 count = (max_num < 1) ? 1 : max_num;
            for (s32 i = 0; i < count; ++i) {
                u8* elem = buf + static_cast<u32>(i) * 0x14u;
                if (elem != nullptr) {
                    botw::abi::call<void>(0x0378c550u, elem);
                    botw::abi::call<void>(0x0378dca0u, elem + 8u);
                }
            }
            fieldAt<gptr<void>>(this, 0x168u) = buf;
            fieldAt<be<s32>>(this, 0x164u) = max_num;
        }
    }
    return true;
}

void DragonIceRoot::calc_() {
    botw::abi::call<void>(0x02579c2cu, this);
    void* actor = dynamicCast<DragonActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (!actor || !botw::abi::call<bool>(0x037966a8u, actor))
        return;

    auto* child = vcallGetCurrentChild();
    if (!child)
        return;

    const f32 f_zero = static_cast<f32>(botw::global_at<be<f32>, 0x100e2e8cu>());
    const f32 f_step = static_cast<f32>(botw::global_at<be<f32>, 0x100e2ea8u>());

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100e2fb8u>(""))) {
            fieldAt<be<u32>>(actor, 0x1804u) =
                static_cast<u32>(fieldAt<be<u32>>(actor, 0x1804u)) & 0xdfffffffu;
            botw::abi::call<void>(0x0257001cu, this);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100e2f3cu>(""))) {
            aiChangeChildRaw(this, rodataStr<0x100e2fe0u>(""), nullptr);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100e2f58u>(""))) {
            botw::abi::call<void>(0x02570100u, this);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100e2ffcu>(""))) {
            botw::abi::call<void>(0x0378a374u, actor, 0u);
            setFinished();
        }
    } else if (aiIsChildChangeable(child)) {
        if (virtualCall<bool>(this, 0xcu, 45u) &&
            static_cast<s32>(fieldAt<be<s32>>(actor, 0x16dcu)) == 3) {
            if (aiIsCurrentChildRaw(this, rodataStr<0x100e2fe0u>("")))
                aiChangeChildRaw(this, rodataStr<0x100e2f58u>(""), nullptr);
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x100e2ee4u>("")))
            aiChangeChildRaw(this, rodataStr<0x100e2eecu>(""), nullptr);

        const u32 flags1804 = static_cast<u32>(fieldAt<be<u32>>(actor, 0x1804u));
        if (((flags1804 >> 8) & 1u) == 0u && ((flags1804 >> 9) & 1u) != 0u) {
            fieldAt<be<s32>>(this, 0x1fcu) = 0;
            if (aiIsCurrentChildRaw(this, rodataStr<0x100e2fe0u>("")) &&
                rawPtr(fieldAt<gptr<void>>(this, 0x3cu)) != nullptr) {
                if (botw::abi::call<u32>(0x0314e354u, rawPtr(fieldAt<gptr<void>>(this, 0x3cu))) !=
                    0u) {
                    botw::abi::call<u32>(0x0314e354u, rawPtr(fieldAt<gptr<void>>(this, 0x3cu)));
                }
                u32 state = static_cast<u32>(fieldAt<be<u32>>(this, 0x1f8u));
                if (state == 6u) {
                    u32 count = 0u;
                    for (s32 i = 0; i < 4; ++i) {
                        if (botw::abi::call<u32>(0x02013aecu, actor, i) != 0u)
                            ++count;
                    }
                    if (count < 4u) {
                        state = botw::global_at<std::array<u8, 4>, 0x100e2ee0u>()[count];
                        fieldAt<be<u32>>(this, 0x1f8u) = state;
                    }
                }
                if (state == 1u)
                    botw::abi::call<void>(0x025701a8u, this);
                else if (state == 2u)
                    botw::abi::call<void>(0x02570298u, this);
                else if (state == 3u)
                    botw::abi::call<void>(0x02570388u, this);
            }
        } else {
            if (static_cast<s32>(fieldAt<be<s32>>(actor, 0x16dcu)) != 3)
                return;
            if (((flags1804 >> 28) & 1u) == 0u) {
                if (static_cast<f32>(fieldAt<be<f32>>(this, 0x200u)) < f_zero) {
                    const s32 timer = static_cast<s32>(fieldAt<be<s32>>(this, 0x1fcu));
                    fieldAt<be<s32>>(this, 0x1fcu) = timer + 1;
                    if (timer > 300) {
                        fieldAt<be<s32>>(this, 0x1fcu) = 0;
                        if (aiIsCurrentChildRaw(this, rodataStr<0x100e2ef4u>(""))) {
                            if (botw::abi::call<u32>(
                                    0x0314e354u, rawPtr(fieldAt<gptr<void>>(this, 0x3cu))) != 0u) {
                                botw::abi::call<u32>(0x0314e354u,
                                                     rawPtr(fieldAt<gptr<void>>(this, 0x3cu)));
                            }
                            s32 count = 0;
                            for (s32 i = 0; i < 4; ++i) {
                                if (botw::abi::call<u32>(0x02013290u, actor, i) != 0u)
                                    ++count;
                            }
                            const u32 state = static_cast<u32>(fieldAt<be<u32>>(this, 0x1f8u));
                            if (state == 1u) {
                                if (count < 3)
                                    botw::abi::call<void>(0x025701a8u, this);
                            } else if (state == 2u) {
                                if (count < 2)
                                    botw::abi::call<void>(0x02570298u, this);
                            } else if (state == 3u) {
                                if (count <= 0)
                                    botw::abi::call<void>(0x02570388u, this);
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x0379241cu, reinterpret_cast<u8*>(this) + 0x200u,
                                          f_step);
                }
            }
        }
    }

    if (static_cast<s32>(fieldAt<be<s32>>(actor, 0x16dcu)) != 3)
        return;

    if (static_cast<f32>(mField224) > f_zero) {
        botw::abi::call<void>(0x0379241cu, &mField224, f_step);
        if (!(static_cast<f32>(mField224) > f_zero)) {
            fieldAt<be<u32>>(this, 0x1f8u) = 4u;
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100e2f88u>(""));
            if (botw::abi::call<u32>(0x020132acu, actor, key.ptr(), -1) != 1u) {
                botw::GuestLocal<sead::SafeString> key2(rodataStr<0x100e2f88u>(""));
                botw::abi::call<void>(0x0200c13cu, actor, 1u, key2.ptr(), -1);
            }
        }
        if (static_cast<s32>(fieldAt<be<s32>>(actor, 0x16dcu)) != 3)
            return;
    }

    void* sub394 = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
    if (static_cast<u32>(fieldAt<be<u32>>(this, 0x1f8u)) < 5u) {
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x01000000u;
        if (sub394 != nullptr)
            botw::abi::call<u32>(0x03713120u, sub394, 0x42u, 1u, 1u, 0u);
    } else {
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & ~0x01000000u;
        if (sub394 != nullptr)
            botw::abi::call<u32>(0x03713120u, sub394, 0x42u, 1u, 0u, 0u);
    }

    if (static_cast<s32>(fieldAt<be<s32>>(actor, 0x16dcu)) != 3)
        return;

    if (static_cast<s32>(fieldAt<be<s32>>(this, 0x1f8u)) == 3) {
        botw::GuestLocal<sead::SafeString> s1(rodataStr<0x100e2fa0u>(""));
        botw::GuestLocal<sead::SafeString> s2(rodataStr<0x100e301cu>(""));
        botw::abi::call<void>(0x02570420u, this, s1.ptr(), s2.ptr());
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x100e2fe0u>("")) &&
        botw::abi::call<u32>(0x02013a90u, actor) == 0u) {
        botw::GuestLocal<sead::SafeString> s1(rodataStr<0x100e2facu>(""));
        botw::GuestLocal<sead::SafeString> s2(rodataStr<0x100e3030u>(""));
        botw::abi::call<void>(0x02570420u, this, s1.ptr(), s2.ptr());
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x1804u)) & 0x10000000u) != 0u)
        return;

    bool any_hit = false;
    if (botw::abi::call<u32>(0x02013bd0u, actor, 0u) != 0u) {
        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x100e2efcu>(""), 2u, 0u);
        any_hit = true;
    }
    if (botw::abi::call<u32>(0x02013bd0u, actor, 1u) != 0u) {
        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x100e2f0cu>(""), 2u, 0u);
        any_hit = true;
    }
    if (botw::abi::call<u32>(0x02013bd0u, actor, 2u) != 0u) {
        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x100e2f1cu>(""), 2u, 0u);
        any_hit = true;
    }
    if (botw::abi::call<u32>(0x02013bd0u, actor, 3u) != 0u) {
        botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x100e2f2cu>(""), 2u, 0u);
        any_hit = true;
    }

    if (any_hit) {
        fieldAt<be<f32>>(this, 0x214u) =
            static_cast<f32>(static_cast<s32>(*rawPtr(mGrudgeSmokeTime_s)));
    }
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x214u)) > f_zero) {
        botw::abi::call<void>(0x0379241cu, reinterpret_cast<u8*>(this) + 0x214u, f_step);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x214u)) > f_zero))
            botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(this) + 0x204u);
    }
}

bool DragonIceRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x02579840u, this, other, 1u) == 0u)
        return false;
    auto* prev = reinterpret_cast<DragonIceRoot*>(dynamicCast<DragonIceRootTypeNode>(other, 0xcu));
    if (prev == nullptr)
        return false;
    void* prev_actor = dynamicCast<DragonActorTypeNode>(rawPtr(prev->mActor), 0xe8u);
    if (prev_actor == nullptr)
        return false;
    void* cur_actor = dynamicCast<DragonActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (cur_actor == nullptr)
        return false;
    mField218 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField218)));
    mField21c = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField21c)));
    mField220 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField220)));
    mField224 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField224)));
    return true;
}

void DragonIceRoot::loadParams_() {
    botw::abi::call<void>(0x0257a494u, this); // uking::ai::DragonRoot::loadParams_
    getStaticParam(&mGrudgeBulletMaxNum_s, "GrudgeBulletMaxNum");
    getStaticParam(&mGrudgeBulletMinInterval_s, "GrudgeBulletMinInterval");
    getStaticParam(&mGrudgeSmokeTime_s, "GrudgeSmokeTime");
    getStaticParam(&mGrudgeEventRail_pre1stSpeed_s, "GrudgeEventRail_pre1stSpeed");
    getStaticParam(&mGrudgeEventRail_1stSpeed_s, "GrudgeEventRail_1stSpeed");
    getStaticParam(&mGrudgeEventRail_pre2ndSpeed_s, "GrudgeEventRail_pre2ndSpeed");
    getStaticParam(&mGrudgeEventRail_2ndSpeed_s, "GrudgeEventRail_2ndSpeed");
    getStaticParam(&mGrudgeEventRail_pre3rdSpeed_s, "GrudgeEventRail_pre3rdSpeed");
    getStaticParam(&mGrudgeEventRail_3rdSpeed_s, "GrudgeEventRail_3rdSpeed");
    getStaticParam(&mGrudgeEventRail_preEndSpeed_s, "GrudgeEventRail_preEndSpeed");
    getStaticParam(&mGrudgeEventRail_EndSpeed_s, "GrudgeEventRail_EndSpeed");
    getStaticParam(&mGrudgeEventRail_ReturnSpeed_s, "GrudgeEventRail_ReturnSpeed");
    getStaticParam(&mGrudgeBulletRate_s, "GrudgeBulletRate");
    getStaticParam(&mGrudgeEventRail_Start_s, "GrudgeEventRail_Start");
    getStaticParam(&mGrudgeEventRail_pre1st_s, "GrudgeEventRail_pre1st");
    getStaticParam(&mGrudgeEventRail_1st_s, "GrudgeEventRail_1st");
    getStaticParam(&mGrudgeEventRail_pre2nd_s, "GrudgeEventRail_pre2nd");
    getStaticParam(&mGrudgeEventRail_2nd_s, "GrudgeEventRail_2nd");
    getStaticParam(&mGrudgeEventRail_pre3rd_s, "GrudgeEventRail_pre3rd");
    getStaticParam(&mGrudgeEventRail_3rd_s, "GrudgeEventRail_3rd");
    getStaticParam(&mGrudgeEventRail_preEnd_s, "GrudgeEventRail_preEnd");
    getStaticParam(&mGrudgeEventRail_End_s, "GrudgeEventRail_End");
    getStaticParam(&mGrudgeEventRail_ReturnToSky_s, "GrudgeEventRail_ReturnToSky");
    getStaticParam(&mGrudgeBulletActorName_s, "GrudgeBulletActorName");
}

BOTW_EXPORT(0x0256f798, &DragonIceRoot::construct);
BOTW_EXPORT(0x0256fb14, &DragonIceRoot::init_);
BOTW_EXPORT(0x0256fea0, &DragonIceRoot::reenter_);
BOTW_EXPORT(0x02570610, &DragonIceRoot::calc_);
BOTW_EXPORT(0x02570f68, &DragonIceRoot::loadParams_);

BOTW_EXPORT(0x02574d2c, &aiHandlePendingChildChange);

} // namespace uking::ai
