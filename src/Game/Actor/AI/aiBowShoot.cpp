#include "Game/Actor/AI/aiBowShoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using WeaponUserTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x100d6b40u>;

struct FixedSafeString32 {
    gptr<char> stringTop{};
    be<u32> vtable{};
    be<s32> bufferSize{};
    char buf[32]{};
};
BOTW_CHECK_SIZE(FixedSafeString32, 0x2c);

} // namespace

bool BowShoot::isChangeable() const { return forwardChildBool<0x34u>(this); }

void BowShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x025269c8u, this);
    mFlagFd = 0u;
    mFlag20 = 0u;
    mFlagFe = -1;
    mFlagFc = 0u;

    u32 matched = 0u;
    if (void* user = dynamicCast<WeaponUserTypeNode>(rawPtr(mActor), 0xe8u)) {
        botw::GuestLocal<FixedSafeString32> str{};
        str.ptr()->stringTop = str.ptr()->buf;
        str.ptr()->vtable = 0x10263950u;
        str.ptr()->bufferSize = 32;
        botw::abi::call<void>(0x030b0fbcu, str.ptr());
        *rawPtr(str.ptr()->stringTop) = '\0';
        str.ptr()->vtable = 0x100d6ad8u;
        botw::abi::call<void>(0x024a1274u, user, str.ptr());

        if (mArrowName.cstr()[0] != '\0') {
            virtualCall<void>(&mArrowName, 0x4u, 2);
            virtualCall<void>(&mArrowName, 0x4u, 2);
            const char* a = mArrowName.cstr();
            virtualCall<void>(str.ptr(), 0x4u, 2);
            const char* b = rawPtr(str.ptr()->stringTop);
            bool eq = (a == b);
            if (!eq) {
                const char* p1 = mArrowName.cstr();
                for (u32 i = 0; i < 0x80001u; ++i) {
                    const u8 c1 = static_cast<u8>(p1[i]);
                    const u8 c2 = static_cast<u8>(b[i]);
                    if (c1 != c2)
                        break;
                    if (c1 == 0u) {
                        eq = true;
                        break;
                    }
                }
            }
            if (!eq)
                matched = 1u;
        }
    }
    botw::abi::call<void>(0x02526cb4u, this, matched);
}

void BowShoot::leave_() { botw::abi::call<void>(0x0252af5cu, this); }

bool BowShoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6d0u, 0x1048b6ccu, 0x100d6a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6a10u>>(type);
}

BOTW_EXPORT(0x025267d0, &BowShoot::isChangeable);
BOTW_EXPORT(0x02527094, &BowShoot::enter_);
BOTW_EXPORT(0x0252b128, &BowShoot::leave_);
BOTW_EXPORT(0x0252b97c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0252b9b8, &aiPostLeave);
BOTW_EXPORT(0x0252b9c4, &BowShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
