#include "Game/Actor/AI/aiBowEquiped.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void BowEquiped::calc_() {
    u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
    if (static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) == 0u) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
    }
    if (actor == nullptr ||
        virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104864a4u>()) == 0u) {
        return;
    }

    botw::abi::call<void>(0x02524288u, this);

    botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x100d66ecu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_a.ptr()) != 0u) {
        if (virtualCall<u32>(actor, 0xe8u, 152u) != 0u) {
            botw::GuestLocal<std::array<be<u8>, 12>> handle;
            (*handle)[0] = 0u;
            fieldAt<be<u32>>(handle.ptr(), 0x4u) = 0u;
            (*handle)[8] = 0u;

            if (static_cast<s32>(fieldAt<be<s32>>(this, 0x30u)) == -1) {
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
                botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
                return;
            }

            const u32 lock =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(this, 0x2cu)));
            u8* proc =
                botw::abi::call<u8*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(this, 0x2cu)),
                                     static_cast<u32>(fieldAt<be<s32>>(this, 0x30u)),
                                     static_cast<u32>(fieldAt<u8>(this, 0x34u)));
            u32 acquired = 0u;
            if (proc != nullptr) {
                if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d6660u;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                if (virtualCall<u32>(proc, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) ==
                    0u) {
                    proc = nullptr;
                }
                acquired = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), proc);
            }
            if (lock != 0u) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
            if (acquired != 0u && static_cast<u32>(fieldAt<be<u32>>(handle.ptr(), 0x4u)) != 0u) {
                botw::abi::call<void>(0x030e0984u, handle.ptr(), 0u);
            }
            botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
            return;
        }

        if (botw::abi::call<u32>(0x02524378u, this) != 0u) {
            if (botw::abi::call<u32>(0x024a1430u, actor) == 0u) {
                botw::abi::call<void>(0x02524104u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02524444u, this) != 0u) {
                u8* arrow = botw::abi::call<u8*>(0x0252482cu, this);
                if (arrow != nullptr) {
                    u8* xlink = rawPtr(fieldAt<gptr<u8>>(arrow, 0x398u));
                    const u32 res = virtualCall<u32>(actor, 0xe8u, 156u);
                    u32 xflags = static_cast<u32>(fieldAt<be<u32>>(xlink, 0x90u));
                    if (res != 0u)
                        xflags |= 0x40u;
                    else
                        xflags &= ~0x40u;
                    fieldAt<be<u32>>(xlink, 0x90u) = xflags;
                    fieldAt<u8>(actor, 0xb0au) = 1u;
                    botw::abi::call<void>(0x02524978u, this, arrow);
                    botw::abi::call<void>(0x02524104u, this);
                }
            }
            return;
        }

        if (static_cast<u32>(fieldAt<be<u32>>(this, 0x20u)) == 0u &&
            fieldAt<u8>(this, 0x24u) == 0u) {
            if (botw::abi::call<u32>(0x02524444u, this) != 0u) {
                botw::abi::call<void>(0x02524c6cu, this);
                fieldAt<u8>(actor, 0xb0au) = 1u;
            }
            return;
        }

        if (botw::abi::call<u32>(0x0378c788u, mArrowLink) != 0u) {
            if (botw::abi::call<u32>(0x02524b1cu, this) == 0u &&
                botw::abi::call<u32>(0x02524bc4u, this) == 0u) {
                fieldAt<be<u16>>(actor, 0xa14u) =
                    static_cast<u16>(static_cast<u16>(fieldAt<be<u16>>(actor, 0xa14u)) | 0x80u);
                return;
            }
            u8* arrow = botw::abi::call<u8*>(0x0378c980u, mArrowLink);
            if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d6660u;
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            }
            if (arrow != nullptr &&
                virtualCall<u32>(arrow, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) != 0u) {
                botw::abi::call<void>(0x02524978u, this, arrow);
                u8* xlink = rawPtr(fieldAt<gptr<u8>>(arrow, 0x398u));
                const u32 res = virtualCall<u32>(actor, 0xe8u, 156u);
                u32 xflags = static_cast<u32>(fieldAt<be<u32>>(xlink, 0x90u));
                if (res != 0u)
                    xflags |= 0x40u;
                else
                    xflags &= ~0x40u;
                fieldAt<be<u32>>(xlink, 0x90u) = xflags;
            }
            fieldAt<be<u16>>(actor, 0xa14u) =
                static_cast<u16>(static_cast<u16>(fieldAt<be<u16>>(actor, 0xa14u)) & 0xff7fu);
            botw::abi::call<void>(0x02524104u, this);
            return;
        }

        if (botw::abi::call<u32>(0x0378c7b0u, mArrowLink) != 0u) {
            botw::abi::call<void>(0x0378c840u, mArrowLink);
            botw::abi::call<void>(0x02524c6cu, this);
            fieldAt<u8>(actor, 0xb0au) = 1u;
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x100d66f4u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, child_b.ptr()) == 0u) {
        return;
    }

    auto* cur_child = vcallGetCurrentChild();
    const bool child_ended = aiIsChildChangeable(cur_child) || aiIsChildFinished(cur_child) ||
                             aiIsChildFailed(cur_child);
    if (child_ended || ((botw::abi::call<u32>(0x02524b1cu, this) != 0u ||
                         botw::abi::call<u32>(0x02524bc4u, this) != 0u ||
                         botw::abi::call<u32>(0x02524d78u, this) != 0u) &&
                        static_cast<u32>(fieldAt<be<u32>>(actor, 0x768u)) != 5u)) {
        u8* held = botw::abi::call<u8*>(0x0378af4cu, actor);
        if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d6660u;
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        }
        if (held != nullptr &&
            virtualCall<u32>(held, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) != 0u) {
            botw::abi::call<void>(0x0378b19cu, actor, 0u);
            botw::abi::call<void>(0x0378dce8u, mBowHandle, held, 0u);
        }
        botw::abi::call<void>(0x02524160u, this);
        return;
    }

    if (static_cast<u8>(mField28) == 0u) {
        if (botw::abi::call<u32>(0x02524d78u, this) != 0u) {
            mField28 = 1u;
        }
        return;
    }

    if (!aiIsChildChangeable(cur_child) && !aiIsChildFinished(cur_child) &&
        !aiIsChildFailed(cur_child)) {
        return;
    }

    if (botw::abi::call<u32>(0x0378af4cu, actor) != 0u) {
        botw::abi::call<void>(0x0378b19cu, actor, 0u);
    }
    botw::abi::call<void>(0x02524160u, this);
}

bool BowEquiped::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6bcu, 0x1048b6c0u, 0x100d65e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d65d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d65c8u>>(type);
}

BOTW_EXPORT(0x02524e30, &BowEquiped::calc_);
BOTW_EXPORT(0x025259c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025259fc, &aiPostLeave);
BOTW_EXPORT(0x02525a08, &BowEquiped::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
