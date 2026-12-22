#include "Game/Actor/AI/aiBeamosCarried.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void BeamosCarried::destroy(BeamosCarried* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x100d3600u);
    void* slot = detail::readPtr(self, 0xf8);
    if (slot != nullptr) {
        void* data = detail::readPtr(slot, 0x00);
        if (detail::readGlobal<u32>(0x1048b5b0u) == 0u) {
            detail::writeGlobal<u32>(0x1048b5b0u, 1u);
            detail::writeGlobal<u32>(0x1048b5b4u, 0x100d35d8u);
        }
        if (data != nullptr &&
            detail::vcallAt<u32>(data, 0x00, 0x0c, detail::globalPtr<u8>(0x1048b5b4u)) == 0u) {
            data = nullptr;
        }
        if (data != nullptr) {
            s32 ref_count = detail::readField<s32>(data, 0x10);
            if (ref_count > 0) {
                --ref_count;
                detail::writeField<s32>(data, 0x10, ref_count);
                if (ref_count <= 0) {
                    detail::writeField<u32>(slot, 0x00, 0u);
                    detail::vcallAt<void>(data, 0x00, 0x1c, 3u);
                }
            }
        }
        detail::writeField<u32>(self, 0xf8, 0u);
    }

    botw::abi::call<void>(0x024bdbf0u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool BeamosCarried::init_(void* heap) {
    if (!botw::abi::call<bool>(0x024bdc64u, this, heap))
        return false;

    gptr<SharedCarryData>* slot = mCarryDataSlot;
    mActiveCarryDataSlot = nullptr;
    if (slot == nullptr)
        return false;

    SharedCarryData* data = *slot;
    if (data == nullptr) {
        data = botw::abi::call<SharedCarryData*>(0x0308e5a0u, 20u, heap, 4u);
        if (data == nullptr)
            return false;
        data->vptr = 0x100d3588u;
        botw::abi::call<void>(0x0378dca0u, data->mSubData);
        data->mRefCount = 1;
        data->vptr = 0x100d35b8u;
        *slot = data;
        mActiveCarryDataSlot = slot;
        return true;
    }

    const auto* typeInfo =
        sead::RuntimeTypeInfo::TypeNode<0x1048b5b0u, 0x1048b5b4u, 0x100d35d8u>::get();
#if BOTW_GUEST_LAYOUT
    const u32 checkFn = *botw::guest_to_host<be<u32>>(static_cast<u32>(data->vptr) + 0xcu);
    if (!botw::abi::call<bool>(checkFn, data, typeInfo))
        return false;
#else
    (void)typeInfo;
#endif

    data->mRefCount = data->mRefCount + 1;
    mActiveCarryDataSlot = slot;
    return true;
}

bool BeamosCarried::updateForPreDelete() { return callSubobject<0x38u, 0x02b1b9f0u, bool>(this); }

void BeamosCarried::leave_() { botw::abi::call<void>(0x024bdc6cu, this); }

BOTW_EXPORT(0x0250d218, &BeamosCarried::init_);
BOTW_EXPORT(0x0250d36c, &BeamosCarried::leave_);
BOTW_EXPORT(0x0250d440, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250d47c, &aiPostLeave);

BOTW_EXPORT(0x0250d074, (&constructAiZero<BeamosCarried, 0x024bdb84u, 0x100d3600u, 0x8u>));
BOTW_EXPORT(0x0250d0fc, &BeamosCarried::destroy);

BOTW_EXPORT(0x0250d60c, &BeamosCarried::updateForPreDelete);

} // namespace uking::ai
