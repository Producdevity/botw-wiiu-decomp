#include "Game/Actor/AI/aiKeeseHangOnCeil.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initPosLink(void* base, s32 offset) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(obj, 0x0c));
    detail::writeField<u32>(obj, 0x18, 0x7fffffffu);
    detail::writeField<u32>(obj, 0x1c, 0u);
    detail::writeField<u32>(obj, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(obj, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(obj, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(obj, 0x2c, 0u);
    detail::writeField<u32>(obj, 0x30, 0u);
}

} // namespace

KeeseHangOnCeil* KeeseHangOnCeil::construct(KeeseHangOnCeil* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KeeseHangOnCeil*>(detail::allocObject(0xc0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0x0c, 0x10116194u);

    void* sub1 = detail::addOffset(self, 0x20);
    detail::writeField<u32>(sub1, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub1, 0x4, 0x08000006u);
    detail::writeField<u8>(sub1, 0x8, 0u);
    detail::writeGuestPtr(sub1, 0x0c, 0x101160c8u);
    initPosLink(sub1, 0x10);

    void* sub2 = detail::addOffset(self, 0x64);
    botw::abi::call<void>(0x0378dca0u, sub2);
    detail::writeField<u32>(sub2, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub2, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub2, 0x14, 0u);
    detail::writeField<u32>(sub2, 0x18, 0u);
    detail::writeField<u8>(sub2, 0x1c, 0u);
    detail::writeGuestPtr(sub2, 0x20, 0x101acf10u);
    initPosLink(sub2, 0x24);

    detail::writeField<u32>(self, 0xbc, detail::readGlobal<u32>(0x101160e0u));
    return self;
}

void KeeseHangOnCeil::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10116164u>(""))) {
            if (aiIsChildFailed(child)) {
                setFailed();
                return;
            }
            botw::abi::call<void>(0x026df970u, this);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10116138u>(""))) {
            if (aiIsChildFailed(child)) {
                setFailed();
                return;
            }
            setFinished();
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10116148u>(""))) {
            botw::abi::call<void>(0x026df9dcu, this);
        } else {
            botw::abi::call<void>(0x026df970u, this);
        }
    } else if (aiIsChildChangeable(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10116140u>(""))) {
            botw::GuestLocal<std::array<u8, 0xa0>> query{};
            botw::abi::call<void>(0x031763a0u, query.ptr());
            for (u32 i = 0u; i < 12u; ++i) {
                detail::writeField<u32>(query.ptr(), 0x4c + static_cast<s32>(i * 4u),
                                        detail::readGlobal<u32>(0x10549864u + i * 4u));
            }
            const u32 radius_bits = detail::readGlobal<u32>(0x101160e0u);
            detail::writeField<u32>(query.ptr(), 0x94, 0u);
            detail::writeField<u32>(query.ptr(), 0x98, radius_bits);
            detail::writeField<u32>(query.ptr(), 0x9c, radius_bits);

            if (botw::abi::call<u32>(0x026dfa8cu, this, query.ptr()) != 0u) {
                botw::abi::call<void>(0x026dfbdcu, this, detail::fieldPtr(query.ptr(), 0x04), 1u,
                                      detail::readField<u32>(query.ptr(), 0x94),
                                      detail::fieldPtr(query.ptr(), 0x7c));
                botw::abi::call<void>(0x026dfe78u, this);
            } else {
                botw::GuestLocal<std::array<u8, 0x0c>> link{};
                botw::abi::call<void>(0x0378dca0u, link.ptr());
                botw::GuestLocal<be<u32>> out_val{};
                botw::GuestLocal<sead::Vector3f> out_vec{};
                if (botw::abi::call<u32>(0x026dff20u, this, link.ptr(), out_val.ptr(),
                                         out_vec.ptr()) != 0u) {
                    botw::abi::call<void>(0x026dfbdcu, this, link.ptr(), 1u,
                                          static_cast<u32>(*out_val), out_vec.ptr());
                    botw::abi::call<void>(0x026dfe78u, this);
                }
                botw::abi::call<void>(0x0378da14u, link.ptr());
            }
            botw::abi::call<void>(0x03176280u, query.ptr(), 2u);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10116174u>(""))) {
            botw::GuestLocal<std::array<u8, 0xa0>> query{};
            botw::abi::call<void>(0x031763a0u, query.ptr());
            for (u32 i = 0u; i < 12u; ++i) {
                detail::writeField<u32>(query.ptr(), 0x4c + static_cast<s32>(i * 4u),
                                        detail::readGlobal<u32>(0x10549864u + i * 4u));
            }
            const u32 radius_bits = detail::readGlobal<u32>(0x101160e0u);
            detail::writeField<u32>(query.ptr(), 0x94, 0u);
            detail::writeField<u32>(query.ptr(), 0x98, radius_bits);
            detail::writeField<u32>(query.ptr(), 0x9c, radius_bits);

            void* actor = detail::ptrOf(mActor);
            if (botw::abi::call<u32>(0x026e0008u, this, query.ptr()) != 0u) {
                botw::abi::call<void>(0x026dfbdcu, this, detail::fieldPtr(query.ptr(), 0x04), 0u,
                                      detail::readField<u32>(query.ptr(), 0x94),
                                      detail::fieldPtr(query.ptr(), 0x7c));
                botw::abi::call<void>(0x0294e1d0u, actor, detail::fieldPtr(query.ptr(), 0x04),
                                      detail::fieldPtr(query.ptr(), 0x4c), 0u);
                botw::abi::call<void>(0x026e01c4u, this);
            } else {
                botw::GuestLocal<std::array<u8, 0x0c>> link{};
                botw::abi::call<void>(0x0378dca0u, link.ptr());
                botw::GuestLocal<be<u32>> out_val{};
                botw::GuestLocal<sead::Vector3f> out_vec{};
                if (botw::abi::call<u32>(0x026e0254u, this, link.ptr(), out_val.ptr(),
                                         out_vec.ptr()) != 0u) {
                    botw::abi::call<void>(0x026dfbdcu, this, link.ptr(), 0u,
                                          static_cast<u32>(*out_val), out_vec.ptr());
                    botw::abi::call<void>(0x0294e1d0u, actor, link.ptr(), nullptr, 0u);
                    botw::abi::call<void>(0x026e01c4u, this);
                } else if (mFlag80 != 0u) {
                    mFlag80 = 0u;
                    botw::abi::call<void>(0x0378da14u, mReceiver64);
                    virtualCallThis<void>(this, 0x84u, 2u, mReceiver64);
                }
                botw::abi::call<void>(0x0378da14u, link.ptr());
            }
            botw::abi::call<void>(0x03176280u, query.ptr(), 2u);
        }
    }

    if (mFlag80 != 0u) {
        const f32 step = detail::readGlobal<f32>(0x10116134u);
        botw::abi::call<void>(0x0379241cu, &mTimerBc, step);
    }

    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x0294e318u, actor) != 0u) {
        auto* target_pos = botw::abi::call<sead::Vector3f*>(0x0294e940u, actor);
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10116158u>(""));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x026e0a00u});
        child->setDynamicParamImpl<0x026e0bb8u>(target_pos, key.ptr(), pmf.ptr());
    }
}

bool KeeseHangOnCeil::handleMessage_(const ksys::Message& message) {
    if (mFlag80 != 0u)
        return false;
    if (!botw::abi::call<bool>(0x02b33a1cu, mReceiver64, &message))
        return false;
    mTimerBc = randomF32(globalRandom()) * 8.0f;
    return true;
}

bool KeeseHangOnCeil::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c770u, 0x1048c774u, 0x10116070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116050u>>(type);
}

BOTW_EXPORT(0x026df578, &KeeseHangOnCeil::construct);
BOTW_EXPORT(0x026e033c, &KeeseHangOnCeil::calc_);
BOTW_EXPORT(0x026e0914, &KeeseHangOnCeil::handleMessage_);
BOTW_EXPORT(0x026e0d04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e0d40, &aiPostLeave);
BOTW_EXPORT(0x026e0d58, &KeeseHangOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
