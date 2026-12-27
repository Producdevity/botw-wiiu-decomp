#include "Game/Actor/AI/aiTargetTypeSelector.h"

#include "Game/Actor/AI/aiGuest.h"
#include <array>

namespace uking::ai {

namespace {

struct TargetLinkHolder {
    be<u32> ptr0;
    be<s32> id4;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(TargetLinkHolder, 0xc);

u32 resolveTargetId(const TargetLinkHolder* holder, LocalStorage<0x0cu>* handle_buf) {
    if (static_cast<s32>(holder->id4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle_buf, 0u);
    } else {
        void* mgr = botw::abi::call<void*>(0x0378d87cu, static_cast<u32>(holder->ptr0));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(holder->ptr0),
                                            static_cast<u32>(holder->id4), holder->flag8);
        if (proc != nullptr) {
            if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1016994cu;
            }
            if (virtualCall<u32>(proc, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                proc = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, handle_buf, proc);
        }
        if (mgr != nullptr) {
            botw::abi::call<void>(0x030bb69cu, mgr);
        }
    }
    return botw::abi::call<u32>(0x030e08e8u, handle_buf);
}

void selectTargetChild(ksys::act::ai::Ai* self, const TargetLinkHolder* holder) {
    if (botw::abi::call<u32>(0x03396390u, holder) != 0u) {
        *rawPtr(fieldAt<gptr<u8>>(self, 0x20u)) = 1;
        aiChangeChildRaw(self, rodataStr<0x101699a4u>(""), nullptr);
        return;
    }
    if (botw::abi::call<u32>(0x03396670u, holder) != 0u) {
        aiChangeChildRaw(self, rodataStr<0x101699bcu>(""), nullptr);
        return;
    }
    if (botw::abi::call<u32>(0x0339822cu, holder) != 0u ||
        botw::abi::call<u32>(0x0339488cu, holder, 0xd75d5f92u) != 0u) {
        aiChangeChildRaw(self, rodataStr<0x101699c8u>(""), nullptr);
        return;
    }
    aiChangeChildRaw(self, rodataStr<0x101699d8u>(""), nullptr);
}

} // namespace

bool TargetTypeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfb8u, 0x1048dfbcu, 0x1016993cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016992cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016991cu>>(type);
}

void TargetTypeSelector::calc_() {
    *rawPtr(fieldAt<gptr<u8>>(this, 0x20u)) = 0;
    auto* child = vcallGetCurrentChild();
    const bool finished_or_failed = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (!finished_or_failed && !aiIsChildChangeable(child)) {
        return;
    }

    void* actor = rawPtr(mActor);
    const auto* holder = botw::abi::call<const TargetLinkHolder*>(0x0294e3b8u, actor);
    if (holder == nullptr || botw::abi::call<u32>(0x0378da88u, holder) == 0u) {
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0xfcffffffu;
        aiSetFailed(this);
        return;
    }

    botw::GuestLocal<LocalStorage<0x0cu>> handle_buf{};
    const u32 target_id = resolveTargetId(holder, handle_buf.ptr());
    const u32 prev_id = static_cast<u32>(fieldAt<be<u32>>(this, 0x24u));
    if (finished_or_failed) {
        if (prev_id != target_id) {
            fieldAt<be<u32>>(actor, 0x364u) =
                static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0xfcffffffu;
            botw::abi::call<void>(0x0294e1d0u, actor, holder, nullptr, nullptr);
            fieldAt<be<u32>>(this, 0x24u) = target_id;
        }
        botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
        selectTargetChild(this, holder);
        return;
    }

    if (prev_id != target_id) {
        fieldAt<be<u32>>(actor, 0x364u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0xfcffffffu;
        botw::abi::call<void>(0x0294e1d0u, actor, holder, nullptr, nullptr);
        fieldAt<be<u32>>(this, 0x24u) = target_id;
        selectTargetChild(this, holder);
    }
    botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2u);
}

void TargetTypeSelector::leave_() { *fieldAt<gptr<u8>>(this, 0x20u) = 0; }

BOTW_EXPORT(0x02932754, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029329c4, &TargetTypeSelector::calc_);
BOTW_EXPORT(0x02932eb8, &TargetTypeSelector::leave_);
BOTW_EXPORT(0x02932f90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02932fcc, &aiPostLeave);
BOTW_EXPORT(0x02932fd8, &TargetTypeSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
