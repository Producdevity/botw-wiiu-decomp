#include "botw/abi.h"
#include "botw/globals.h"
#include "Game/UI/uiScreenXLinkLayout.h"
#include "prim/seadSafeString.h"

namespace uking::ui {
namespace {

struct LayoutScreen {
    BOTW_PAD(0x00, 0x18);
    gptr<ScreenLayout> layout;
    BOTW_PAD(0x1c, 0x5c);
    sead::SafeString name;
    BOTW_PAD(0x80, 8);
    gptr<ScreenControllerInterface> controller;
};
BOTW_CHECK_SIZE(LayoutScreen, 0x8c);
BOTW_CHECK_OFFSET(LayoutScreen, name, 0x78);
BOTW_CHECK_OFFSET(LayoutScreen, controller, 0x88);

struct ScreenUserArgs {
    BOTW_PAD(0x00, 8);
    gptr<void> transform;
    BOTW_PAD(0x0c, 8);
    be<u32> animationCount;
    BOTW_PAD(0x18, 4);
    gptr<gptr<const char>> animationNames;
};
BOTW_CHECK_SIZE(ScreenUserArgs, 0x20);

template <typename T> void allocateEntries(sead::Buffer<T>& buffer, ScreenHeap* heap, s32 count) {
    if (count <= 0)
        return;
    if (!heap) {
        void* mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
        heap = botw::abi::call<ScreenHeap*>(0x030aa1acu, mgr);
    }
    T* entries = heap->allocate<T>(count);
    if (!entries)
        return;
    for (s32 i = 0; i < count; ++i)
        entries[i].clear();
    buffer.mBuffer = entries;
    buffer.mSize = count;
}

struct ScreenInitializationData {
    u32 interfaceVtable;
    u32 controllerVtable;
    u32 nameFormat;
};

[[maybe_unused]] void initializeScreen(LayoutScreen* screen, ScreenHeap* heap, s32 paneCount,
                                       ScreenInitializationData data) {
    if (!paneCount)
        return;
    auto* controller = botw::abi::call<ScreenController*>(
        0x0308e5a0u, static_cast<u32>(sizeof(ScreenController)), heap, 4);
    if (controller) {
        controller->interface.user = nullptr;
#if BOTW_GUEST_LAYOUT
        controller->interface.vtable = gptr<const void>::from_raw(data.interfaceVtable);
        controller->vtable = gptr<const void>::from_raw(data.controllerVtable);
#endif
        controller->panes = {};
        controller->animations = {};
        controller->animationCount = 0;
    }
    screen->name.callAssureTermination();
    allocateEntries(controller->panes, heap, paneCount);
    botw::GuestLocal<ScreenLayoutVisitor> visitor;
    botw::abi::call<void>(0x03a3cf10u, visitor.ptr(), static_cast<ScreenLayout*>(screen->layout),
                          heap, &controller->panes);
    const s32 slotCount =
        static_cast<s32>(collectPanes(screen->layout->rootPane, 0, visitor.ptr()));
    allocateEntries(controller->animations, heap, slotCount);
    controller->animationCount =
        static_cast<u16>(gatherAnimations(&controller->animations, &controller->panes, heap));

    botw::GuestLocal<sead::SafeString> screenName(screen->name.cstr());
    const s32 capacity = screenName->calcLength() + 5;
    botw::GuestLocal<sead::BufferedSafeString> name;
    heap->allocateString(*name, capacity);
    botw::abi::call<void>(0x030b0e10u, name.ptr(), data.nameFormat, screen->name.cstr());
    name->callAssureTermination();
    botw::GuestLocal<ScreenUserArgs> args;
    botw::abi::call<void>(0x03ba0c50u, args.ptr(), name->cstr(), controller);
    args->animationCount = static_cast<u16>(controller->animationCount);
    auto* names = botw::abi::call<gptr<const char>*>(
        0x0308e5b4u, static_cast<u32>(args->animationCount) * 4u, heap, 4);
    for (u32 i = 0; i < controller->animationCount; ++i)
        names[i] = controller->animations[i].name;
    args->animationNames = names;
#if BOTW_GUEST_LAYOUT
    args->transform = gptr<void>::from_raw(0x10549864u);
#endif
    void* manager = botw::global_at<gptr<void>, 0x1047f018u>();
    controller->interface.user =
        botw::abi::call<ScreenUser*>(0x03b877c4u, manager, args.ptr(), heap, 0);
    botw::abi::call<void>(0x03b9f1c8u, static_cast<ScreenUser*>(controller->interface.user), heap);
    const u32 flag = botw::abi::call<u32>(0x03a3dd94u, static_cast<ScreenLayout*>(screen->layout));
    controller->interface.user->layoutFlag = static_cast<u8>(flag);
    botw::abi::call<void>(0x03b9f6bcu, static_cast<ScreenUser*>(controller->interface.user), 0);
    screen->controller = controller ? &controller->interface : nullptr;
}

template <u32 Interface, u32 Controller, u32 Format>
void initializeScreenXLink(LayoutScreen* screen, ScreenHeap* heap, s32 paneCount) {
    initializeScreen(screen, heap, paneCount, {Interface, Controller, Format});
}

} // namespace

BOTW_EXPORT(0x02f3a540, &initializeScreenXLink<0x1022a9c0u, 0x1022aa90u, 0x1022a998u>);
BOTW_EXPORT(0x02f3c63c, &initializeScreenXLink<0x1022b2a4u, 0x1022b35cu, 0x1022b214u>);
BOTW_EXPORT(0x02f44864, &initializeScreenXLink<0x1022bb78u, 0x1022bce4u, 0x1022ba18u>);
BOTW_EXPORT(0x02f4bb18, &initializeScreenXLink<0x1022cdd8u, 0x1022cf78u, 0x1022cc50u>);
BOTW_EXPORT(0x02f4f688, &initializeScreenXLink<0x1022d944u, 0x1022d9d0u, 0x1022d91cu>);
BOTW_EXPORT(0x02f5c028, &initializeScreenXLink<0x1022e4acu, 0x1022e628u, 0x1022e2d4u>);
BOTW_EXPORT(0x02f6e3b0, &initializeScreenXLink<0x1022f570u, 0x1022f784u, 0x1022f300u>);
BOTW_EXPORT(0x02f6f7ec, &initializeScreenXLink<0x1023081cu, 0x102308acu, 0x102307f4u>);
BOTW_EXPORT(0x02f7abf0, &initializeScreenXLink<0x102310bcu, 0x102313d0u, 0x10230ec4u>);
BOTW_EXPORT(0x02f7c2dc, &initializeScreenXLink<0x1023237cu, 0x102323fcu, 0x10232354u>);
BOTW_EXPORT(0x02f7e650, &initializeScreenXLink<0x10232b04u, 0x10232bbcu, 0x10232a74u>);
BOTW_EXPORT(0x02f839e4, &initializeScreenXLink<0x1023338cu, 0x10233468u, 0x1023322cu>);
BOTW_EXPORT(0x02f84a08, &initializeScreenXLink<0x10233d9cu, 0x10233e28u, 0x10233d74u>);
BOTW_EXPORT(0x02f86168, &initializeScreenXLink<0x102344a4u, 0x10234534u, 0x10234414u>);
BOTW_EXPORT(0x02f870c4, &initializeScreenXLink<0x10234b7cu, 0x10234bfcu, 0x10234b54u>);
BOTW_EXPORT(0x02f8a324, &initializeScreenXLink<0x102352ccu, 0x102353a0u, 0x1023523cu>);
BOTW_EXPORT(0x02f8c050, &initializeScreenXLink<0x10235cb4u, 0x10235d34u, 0x10235c24u>);
BOTW_EXPORT(0x02f8d48c, &initializeScreenXLink<0x1023663cu, 0x102366f4u, 0x102365acu>);
BOTW_EXPORT(0x02f8e570, &initializeScreenXLink<0x10236d5cu, 0x10236de8u, 0x10236d34u>);
BOTW_EXPORT(0x02f905b0, &initializeScreenXLink<0x10237418u, 0x102374e8u, 0x102373f0u>);
BOTW_EXPORT(0x02f92cdc, &initializeScreenXLink<0x10237ddcu, 0x10237eacu, 0x10237ce4u>);
BOTW_EXPORT(0x02f95754, &initializeScreenXLink<0x10238744u, 0x102387c4u, 0x1023871cu>);
BOTW_EXPORT(0x02f96754, &initializeScreenXLink<0x1023903cu, 0x102390bcu, 0x10239014u>);
BOTW_EXPORT(0x02f98a04, &initializeScreenXLink<0x102396e4u, 0x10239778u, 0x102396bcu>);
BOTW_EXPORT(0x02f9ab2c, &initializeScreenXLink<0x10239e54u, 0x10239f0cu, 0x10239dc4u>);
BOTW_EXPORT(0x02f9c500, &initializeScreenXLink<0x1023a67cu, 0x1023a74cu, 0x1023a654u>);
BOTW_EXPORT(0x02f9dc98, &initializeScreenXLink<0x1023aea4u, 0x1023af34u, 0x1023ae7cu>);
BOTW_EXPORT(0x02f9eaa8, &initializeScreenXLink<0x1023b574u, 0x1023b604u, 0x1023b54cu>);
BOTW_EXPORT(0x02f9fab8, &initializeScreenXLink<0x1023bc0cu, 0x1023bca0u, 0x1023bbe4u>);
BOTW_EXPORT(0x02fa3f14, &initializeScreenXLink<0x1023c364u, 0x1023c440u, 0x1023c2d4u>);
BOTW_EXPORT(0x02fa4ec0, &initializeScreenXLink<0x1023d334u, 0x1023d3c8u, 0x1023d30cu>);
BOTW_EXPORT(0x02fa6444, &initializeScreenXLink<0x1023da4cu, 0x1023daccu, 0x1023d9bcu>);
BOTW_EXPORT(0x02fa76d4, &initializeScreenXLink<0x1023e13cu, 0x1023e1bcu, 0x1023e114u>);
BOTW_EXPORT(0x02fa9554, &initializeScreenXLink<0x1023e800u, 0x1023e8d0u, 0x1023e7d8u>);
BOTW_EXPORT(0x02faa698, &initializeScreenXLink<0x1023f0acu, 0x1023f13cu, 0x1023f084u>);
BOTW_EXPORT(0x02fab498, &initializeScreenXLink<0x1023f77cu, 0x1023f7fcu, 0x1023f754u>);
BOTW_EXPORT(0x02fac354, &initializeScreenXLink<0x1023fe1cu, 0x1023feacu, 0x1023fdf4u>);
BOTW_EXPORT(0x02fae940, &initializeScreenXLink<0x10240524u, 0x102405a4u, 0x10240494u>);
BOTW_EXPORT(0x02fb7d34, &initializeScreenXLink<0x10240ee8u, 0x10241114u, 0x10240d10u>);
BOTW_EXPORT(0x02fb940c, &initializeScreenXLink<0x10241adcu, 0x10241b5cu, 0x10241ab4u>);
BOTW_EXPORT(0x02fba7e4, &initializeScreenXLink<0x102421d4u, 0x10242254u, 0x102421acu>);
BOTW_EXPORT(0x02fc6f00, &initializeScreenXLink<0x10242be0u, 0x10242dc4u, 0x102429e8u>);
BOTW_EXPORT(0x02fcc3c4, &initializeScreenXLink<0x10243ab4u, 0x10243b84u, 0x10243954u>);
BOTW_EXPORT(0x02fce21c, &initializeScreenXLink<0x102444e0u, 0x102445b0u, 0x102444b8u>);
BOTW_EXPORT(0x02fd255c, &initializeScreenXLink<0x10244edcu, 0x10244f9cu, 0x10244db4u>);
BOTW_EXPORT(0x02fd3c74, &initializeScreenXLink<0x10245854u, 0x102458d4u, 0x102457c4u>);
BOTW_EXPORT(0x02fd5794, &initializeScreenXLink<0x10245f4cu, 0x10245fccu, 0x10245f24u>);
BOTW_EXPORT(0x02fd83e4, &initializeScreenXLink<0x102469b4u, 0x10246a6cu, 0x102468bcu>);
BOTW_EXPORT(0x02fd9284, &initializeScreenXLink<0x10247254u, 0x102472e0u, 0x1024722cu>);
BOTW_EXPORT(0x02fddf4c, &initializeScreenXLink<0x102479d4u, 0x10247abcu, 0x102478dcu>);
BOTW_EXPORT(0x02fdf0d8, &initializeScreenXLink<0x1024831cu, 0x1024839cu, 0x102482f4u>);
BOTW_EXPORT(0x02fe0010, &initializeScreenXLink<0x102489bcu, 0x10248a3cu, 0x10248994u>);
BOTW_EXPORT(0x02fe7f6c, &initializeScreenXLink<0x10249208u, 0x10249300u, 0x10249110u>);
BOTW_EXPORT(0x02fe95cc, &initializeScreenXLink<0x10249b74u, 0x10249bf4u, 0x10249b4cu>);
BOTW_EXPORT(0x02feb3b8, &initializeScreenXLink<0x1024a394u, 0x1024a414u, 0x1024a26cu>);
BOTW_EXPORT(0x02ff9ca8, &initializeScreenXLink<0x1024ac04u, 0x1024acd4u, 0x1024ab64u>);
BOTW_EXPORT(0x02ffd3e4, &initializeScreenXLink<0x1024be78u, 0x1024c024u, 0x1024bce8u>);
BOTW_EXPORT(0x02ffe5e4, &initializeScreenXLink<0x1024c874u, 0x1024c8f4u, 0x1024c84cu>);
BOTW_EXPORT(0x03000948, &initializeScreenXLink<0x1024cf5cu, 0x1024d02cu, 0x1024cf24u>);
BOTW_EXPORT(0x030078e8, &initializeScreenXLink<0x1024da9cu, 0x1024dc64u, 0x1024da74u>);
BOTW_EXPORT(0x0300ca7c, &initializeScreenXLink<0x1024eff8u, 0x1024f0c8u, 0x1024efc0u>);
BOTW_EXPORT(0x0300d99c, &initializeScreenXLink<0x1024f6dcu, 0x1024f770u, 0x1024f6b4u>);
BOTW_EXPORT(0x0300e7b4, &initializeScreenXLink<0x1024fd84u, 0x1024fe04u, 0x1024fd5cu>);
BOTW_EXPORT(0x0300ff24, &initializeScreenXLink<0x10250484u, 0x10250518u, 0x102503f4u>);
BOTW_EXPORT(0x03013250, &initializeScreenXLink<0x10250cfcu, 0x10250dbcu, 0x10250c04u>);
BOTW_EXPORT(0x03015dd0, &initializeScreenXLink<0x10251694u, 0x10251724u, 0x1025159cu>);
BOTW_EXPORT(0x0301b2dc, &initializeScreenXLink<0x10252134u, 0x10252254u, 0x1025202cu>);
BOTW_EXPORT(0x0301f6f8, &initializeScreenXLink<0x10252d74u, 0x10252e24u, 0x10252bacu>);
BOTW_EXPORT(0x03020d7c, &initializeScreenXLink<0x102535b4u, 0x10253634u, 0x1025358cu>);
BOTW_EXPORT(0x03022af4, &initializeScreenXLink<0x10253cacu, 0x10253d2cu, 0x10253c84u>);
BOTW_EXPORT(0x030290e4, &initializeScreenXLink<0x10254630u, 0x10254798u, 0x10254468u>);
BOTW_EXPORT(0x0302fdf4, &initializeScreenXLink<0x102554b0u, 0x10255608u, 0x102552e8u>);
BOTW_EXPORT(0x03031608, &initializeScreenXLink<0x1025640cu, 0x1025648cu, 0x1025637cu>);
BOTW_EXPORT(0x03039328, &initializeScreenXLink<0x10256bbcu, 0x10256ca4u, 0x10256b2cu>);
BOTW_EXPORT(0x0303dd40, &initializeScreenXLink<0x10257758u, 0x10257848u, 0x102575f8u>);
BOTW_EXPORT(0x0303f170, &initializeScreenXLink<0x1025807cu, 0x102580fcu, 0x10257fecu>);
BOTW_EXPORT(0x03043450, &initializeScreenXLink<0x1025878cu, 0x10258938u, 0x102586fcu>);
BOTW_EXPORT(0x03044670, &initializeScreenXLink<0x10259284u, 0x10259304u, 0x1025925cu>);
BOTW_EXPORT(0x030604b8, &initializeScreenXLink<0x1025ac6cu, 0x1025ad28u, 0x1025ac44u>);
BOTW_EXPORT(0x035ecf90, &initializeScreenXLink<0x102f2abcu, 0x102f2b38u, 0x102f2a94u>);
BOTW_EXPORT(0x035edcf0, &initializeScreenXLink<0x102f309cu, 0x102f3124u, 0x102f3074u>);
BOTW_EXPORT(0x035ef744, &initializeScreenXLink<0x102f3704u, 0x102f3784u, 0x102f3674u>);
BOTW_EXPORT(0x035f2130, &initializeScreenXLink<0x102f3cccu, 0x102f3e24u, 0x102f3ca4u>);
BOTW_EXPORT(0x035f3504, &initializeScreenXLink<0x102f50bcu, 0x102f5138u, 0x102f5094u>);
BOTW_EXPORT(0x035f645c, &initializeScreenXLink<0x102f570cu, 0x102f58a8u, 0x102f567cu>);
BOTW_EXPORT(0x035f741c, &initializeScreenXLink<0x102f6134u, 0x102f61b4u, 0x102f610cu>);
BOTW_EXPORT(0x035fa604, &initializeScreenXLink<0x102f6b94u, 0x102f6c14u, 0x102f6b6cu>);
BOTW_EXPORT(0x035fcba8, &initializeScreenXLink<0x102f724cu, 0x102f7304u, 0x102f7154u>);
BOTW_EXPORT(0x03602048, &initializeScreenXLink<0x102f7db4u, 0x102f7e34u, 0x102f7d8cu>);
BOTW_EXPORT(0x03604d80, &initializeScreenXLink<0x102f8b04u, 0x102f8c20u, 0x102f8a0cu>);
BOTW_EXPORT(0x03608fb8, &initializeScreenXLink<0x102f901cu, 0x102f91ecu, 0x102f8f6cu>);
BOTW_EXPORT(0x0360c814, &initializeScreenXLink<0x102fa148u, 0x102fa240u, 0x102fa030u>);
BOTW_EXPORT(0x0361675c, &initializeScreenXLink<0x102fad54u, 0x102fb094u, 0x102fabe4u>);

} // namespace uking::ui
