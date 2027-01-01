#include "Game/UI/uiScreenXLinkController.h"

#include "botw/abi.h"

namespace uking::ui {

namespace {

template <typename Entry> const char* entryName(const sead::Buffer<Entry>& entries, u32 index) {
#if BOTW_GUEST_LAYOUT
    const u32 slot = entries.isRangeValid(index) ? index : 0;
    const u32 address = entries.mBuffer.raw() + slot * static_cast<u32>(sizeof(Entry)) +
                        static_cast<u32>(offsetof(Entry, name));
    return *botw::guest_to_host<gptr<const char>>(address);
#else
    return entries[index].name;
#endif
}

} // namespace

const char* ScreenController::getPaneName(u32 index) const { return entryName(panes, index); }

const char* ScreenController::getAnimationName(u32 index) const {
    return entryName(animations, index);
}

namespace {

struct ScreenActionOwner {
    BOTW_PAD(0x00, 0x8c);
    gptr<ScreenControllerInterface> controller;

    void emitByName(const char* name) const {
        ScreenUser* user = controller->user;
        if (user)
            botw::abi::tail_call<void>(0x03b91130u, user, name);
    }
};
BOTW_CHECK_SIZE(ScreenActionOwner, 0x90);
BOTW_CHECK_OFFSET(ScreenActionOwner, controller, 0x8c);

} // namespace

BOTW_EXPORT(0x02f3a478, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f3c574, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f4478c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f4ba50, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f4f5c0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f5bf60, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f6e2e8, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f6f724, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f7ab18, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f7c214, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f7e588, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f8391c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f84940, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f860a0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f86ffc, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f8a24c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f8bf88, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f8d3c4, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f8e4a8, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f904e8, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f92c04, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9568c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9668c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9893c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9aa64, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9c438, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9dbd0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9e9e0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02f9f9f0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fa3e4c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fa4df8, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fa637c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fa760c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fa948c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02faa5d0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fab3d0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fac28c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fae878, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fb7c6c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fb9344, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fba71c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fc6e38, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fcc2fc, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fce154, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fd2494, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fd3bac, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fd56cc, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fd831c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fd91bc, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fdde84, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fdf010, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fdff48, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fe7ea4, &ScreenController::getPaneName);
BOTW_EXPORT(0x02fe9504, &ScreenController::getPaneName);
BOTW_EXPORT(0x02feb2f0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02ff9be0, &ScreenController::getPaneName);
BOTW_EXPORT(0x02ffd31c, &ScreenController::getPaneName);
BOTW_EXPORT(0x02ffe51c, &ScreenController::getPaneName);
BOTW_EXPORT(0x03000880, &ScreenController::getPaneName);
BOTW_EXPORT(0x03007820, &ScreenController::getPaneName);
BOTW_EXPORT(0x0300c9b4, &ScreenController::getPaneName);
BOTW_EXPORT(0x0300d8d4, &ScreenController::getPaneName);
BOTW_EXPORT(0x0300e6ec, &ScreenController::getPaneName);
BOTW_EXPORT(0x0300fe5c, &ScreenController::getPaneName);
BOTW_EXPORT(0x03013178, &ScreenController::getPaneName);
BOTW_EXPORT(0x03015d08, &ScreenController::getPaneName);
BOTW_EXPORT(0x0301b214, &ScreenController::getPaneName);
BOTW_EXPORT(0x0301f630, &ScreenController::getPaneName);
BOTW_EXPORT(0x03020cb4, &ScreenController::getPaneName);
BOTW_EXPORT(0x03022a2c, &ScreenController::getPaneName);
BOTW_EXPORT(0x0302901c, &ScreenController::getPaneName);
BOTW_EXPORT(0x0302fd2c, &ScreenController::getPaneName);
BOTW_EXPORT(0x03031540, &ScreenController::getPaneName);
BOTW_EXPORT(0x03039260, &ScreenController::getPaneName);
BOTW_EXPORT(0x0303dc78, &ScreenController::getPaneName);
BOTW_EXPORT(0x0303f0a8, &ScreenController::getPaneName);
BOTW_EXPORT(0x03043388, &ScreenController::getPaneName);
BOTW_EXPORT(0x030445a8, &ScreenController::getPaneName);
BOTW_EXPORT(0x030603f0, &ScreenController::getPaneName);
BOTW_EXPORT(0x035ecec8, &ScreenController::getPaneName);
BOTW_EXPORT(0x035edc28, &ScreenController::getPaneName);
BOTW_EXPORT(0x035ef67c, &ScreenController::getPaneName);
BOTW_EXPORT(0x035f2068, &ScreenController::getPaneName);
BOTW_EXPORT(0x035f343c, &ScreenController::getPaneName);
BOTW_EXPORT(0x035f6394, &ScreenController::getPaneName);
BOTW_EXPORT(0x035f7354, &ScreenController::getPaneName);
BOTW_EXPORT(0x035fa53c, &ScreenController::getPaneName);
BOTW_EXPORT(0x035fcae0, &ScreenController::getPaneName);
BOTW_EXPORT(0x03601f80, &ScreenController::getPaneName);
BOTW_EXPORT(0x03604cb8, &ScreenController::getPaneName);
BOTW_EXPORT(0x03608ef0, &ScreenController::getPaneName);
BOTW_EXPORT(0x0360c74c, &ScreenController::getPaneName);
BOTW_EXPORT(0x03616694, &ScreenController::getPaneName);

BOTW_EXPORT(0x02f3a4c8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f3c5c4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f447dc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f4baa0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f4f610, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f5bfb0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f6e338, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f6f774, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f7ab68, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f7c264, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f7e5d8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8396c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f84990, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f860f0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8704c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8a29c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8bfd8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8d414, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f8e4f8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f90538, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f92c54, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f956dc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f966dc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9898c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9aab4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9c488, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9dc20, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9ea30, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02f9fa40, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fa3e9c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fa4e48, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fa63cc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fa765c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fa94dc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02faa620, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fab420, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fac2dc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fae8c8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fb7cbc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fb9394, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fba76c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fc6e88, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fcc34c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fce1a4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fd24e4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fd3bfc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fd571c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fd836c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fd920c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fdded4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fdf060, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fdff98, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fe7ef4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02fe9554, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02feb340, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02ff9c30, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02ffd36c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x02ffe56c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x030008d0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03007870, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0300ca04, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0300d924, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0300e73c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0300feac, &ScreenController::getAnimationName);
BOTW_EXPORT(0x030131c8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03015d58, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0301b264, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0301f680, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03020d04, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03022a7c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0302906c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0302fd7c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03031590, &ScreenController::getAnimationName);
BOTW_EXPORT(0x030392b0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0303dcc8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0303f0f8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x030433d8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x030445f8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03060440, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035ecf18, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035edc78, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035ef6cc, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035f20b8, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035f348c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035f63e4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035f73a4, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035fa58c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x035fcb30, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03601fd0, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03604d08, &ScreenController::getAnimationName);
BOTW_EXPORT(0x03608f40, &ScreenController::getAnimationName);
BOTW_EXPORT(0x0360c79c, &ScreenController::getAnimationName);
BOTW_EXPORT(0x036166e4, &ScreenController::getAnimationName);

BOTW_EXPORT(0x02f3a980, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f3ca7c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f44ca4, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f4bf58, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f4fac8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f5c468, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f6e7f0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f6fc2c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f7b030, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f7c71c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f7ea90, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f83e24, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f84e48, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f865a8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f87504, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f8a764, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f8c490, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f8d8cc, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f8e9b0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f909f0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9311c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f95b94, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f96b94, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f98e44, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9af6c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9c940, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9e0d8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9eee8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02f9fef8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fa4354, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fa5300, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fa6884, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fa7b14, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fa9994, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02faaad8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fab8d8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fac794, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02faed80, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fb8174, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fb984c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fbac24, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fc7340, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fcc804, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fce65c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fd299c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fd40b4, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fd5bd4, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fd8824, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fd96c4, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fde38c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fdf518, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fe0450, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fe83ac, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02fe9a0c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02feb7f8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02ffa0e8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02ffd824, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x02ffea24, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03000d88, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03007d28, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0300cebc, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0300dddc, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0300ebf4, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03010364, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03013690, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03016210, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0301b71c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0301fb38, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x030211bc, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03022f34, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03029524, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03030234, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03031a48, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03039768, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0303e180, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0303f5b0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03043890, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03044ab0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x030608f8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035ed3d0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035ee130, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035efb84, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035f2570, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035f3944, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035f689c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035f785c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035faa44, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x035fcfe8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03602488, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x036051c0, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x036093f8, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x0360cc54, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03616b9c, &ScreenActionOwner::emitByName);
BOTW_EXPORT(0x03a41f60, &ScreenActionOwner::emitByName);

} // namespace uking::ui
