#include "botw/abi.h"
#include "botw/globals.h"
#include "Game/UI/uiScreenXLinkLayout.h"
#include "prim/seadSafeString.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace uking::ui {
namespace {

template <typename T> T* bufferEntry(const sead::Buffer<T>& buffer, u32 index) {
#if BOTW_GUEST_LAYOUT
    // Invalid indices produce a store at guest address zero.
    const u32 address =
        buffer.isRangeValid(index) ? buffer.mBuffer.raw() + index * static_cast<u32>(sizeof(T)) : 0;
    return reinterpret_cast<T*>(botw_guest_mem + address);
#else
    if (!buffer.isRangeValid(index))
        std::abort();
    return &buffer.mBuffer[index];
#endif
}

struct PaneTag {
    BOTW_PAD(0, 4);
    be<u32> dataOffset;
    const char* value() const { return reinterpret_cast<const char*>(this) + dataOffset; }
};
BOTW_CHECK_OFFSET(PaneTag, dataOffset, 4);

struct PaneType {
    gptr<PaneType> parent;
};

bool isPartsPane(LayoutPane* pane) {
    auto& parts = botw::global_at<PaneType, 0x10491790u>();
    auto& initialized = botw::global_at<be<u32>, 0x10486670u>();
    if (!initialized) {
        initialized = 1;
        auto& root = botw::global_at<PaneType, 0x10491704u>();
        auto& rootInitialized = botw::global_at<be<u32>, 0x10486668u>();
        if (!rootInitialized) {
            rootInitialized = 1;
            root.parent = nullptr;
        }
        parts.parent = &root;
    }
    if (!pane)
        return false;
    const u32 target = pane->vtable[0x14 / sizeof(u32)];
    auto* type = botw::abi::call<PaneType*>(target, pane);
    for (; type; type = type->parent) {
        if (type == &parts)
            return true;
    }
    return false;
}

const char* copyName(const sead::SafeString& source, ScreenHeap* heap) {
    botw::GuestLocal<sead::BufferedSafeString> name;
    heap->allocateString(*name, source.calcLength() + 1);
    name->assignCopy(source);
    name->callAssureTermination();
    return name->cstr();
}

const char* qualifyPaneName(const char* paneName, u32 depth, ScreenLayoutVisitor& visitor) {
    if (!depth)
        return paneName;
    botw::GuestLocal<sead::FixedSafeString<128>> prefix(0x1035d780u);
    switch (depth) {
    case 1: {
        botw::GuestLocal<sead::SafeString> root(visitor.rootName(1));
        prefix->assignCopy(*root);
        break;
    }
    case 2:
        botw::abi::call<void>(0x030b0e10u, prefix.ptr(), 0x1035d820u, visitor.rootName(1),
                              visitor.rootName(2));
        break;
    case 3:
        botw::abi::call<void>(0x030b0e10u, prefix.ptr(), 0x1035d844u, visitor.rootName(1),
                              visitor.rootName(2), visitor.rootName(3));
        break;
    case 4:
        botw::abi::call<void>(0x030b0e10u, prefix.ptr(), 0x1035d828u, visitor.rootName(1),
                              visitor.rootName(2), visitor.rootName(3), visitor.rootName(4));
        break;
    }
    botw::GuestLocal<sead::FixedSafeString<128>> full(0x1035d780u);
    prefix->callAssureTermination();
    botw::abi::call<void>(0x030b0e10u, full.ptr(), 0x1035d820u, prefix->cstr(), paneName);
    return copyName(*full, visitor.heap);
}

} // namespace

u32 collectPanes(LayoutPane* pane, u32 depth, ScreenLayoutVisitor* visitor) {
    u32 count = 0;
    auto* tag = botw::abi::call<const PaneTag*>(0x03c49d3cu, pane, 0x1035d834u);
    if (tag) {
        auto* entry = bufferEntry(*visitor->panes, visitor->currentPane);
        entry->pane = pane;
        entry->layout = visitor->layouts[depth < 6 ? depth : 0];
        entry->name = qualifyPaneName(pane->name, depth, *visitor);
        ++visitor->currentPane;
        count = 1;
        for (auto* p = tag->value(); *p; ++p)
            if (*p == ',')
                ++count;
    }
    if (isPartsPane(pane)) {
        if (++depth > 5)
            return count;
        visitor->layouts[depth] = pane->parts;
    }
    auto* end = reinterpret_cast<LayoutPane*>(&pane->firstChild);
    for (LayoutPane* child = pane->firstChild; child != end; child = child->next) {
#if BOTW_GUEST_LAYOUT
        count += botw::abi::call<u32>(0x03a3cf7cu, child, depth, visitor);
#else
        count += collectPanes(child, depth, visitor);
#endif
    }
    return count;
}

namespace {

const char* animationName(const ScreenPane& entry, const sead::SafeString& token,
                          ScreenHeap* heap) {
    if (!entry.layout->parent)
        return copyName(token, heap);
    botw::GuestLocal<sead::SafeString> fullName(entry.name);
    botw::GuestLocal<sead::SafeString> shortName(entry.pane->name);
    const s32 prefix = fullName->calcLength() - shortName->calcLength();
    botw::GuestLocal<sead::BufferedSafeString> name;
    heap->allocateString(*name, prefix + token.calcLength() + 1);
    if (prefix < 0)
        name->assignCopy(*fullName);
    else
        name->copy(*fullName, prefix);
    const s32 offset = name->calcLength();
    const s32 length = std::min(token.calcLength(), name->mBufferSize - offset - 1);
    if (length > 0) {
        char* destination = const_cast<char*>(name->cstr()) + offset;
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x04004fd0u, destination, token.cstr(), length, 0);
#else
        std::memmove(destination, token.cstr(), length);
#endif
        destination[length] = '\0';
    }
    name->callAssureTermination();
    return name->cstr();
}

bool hasAnimation(const sead::Buffer<ScreenAnimation>& animations, u32 count,
                  const void* animation) {
    for (u32 i = 0; i < count; ++i)
        if (animations.mBuffer[i].animation == animation)
            return true;
    return false;
}

} // namespace

u32 gatherAnimations(sead::Buffer<ScreenAnimation>* animations,
                     const sead::Buffer<ScreenPane>* panes, ScreenHeap* heap) {
    u32 count = 0;
    const ScreenPane* pane = panes->mBuffer;
#if BOTW_GUEST_LAYOUT
    const u32 byteSize = static_cast<u32>(panes->size()) * static_cast<u32>(sizeof(ScreenPane));
    const auto* end = botw::guest_to_host<ScreenPane>(panes->mBuffer.raw() + byteSize);
#else
    const auto* end = pane + panes->size();
#endif
    for (; pane != end; ++pane) {
        auto* tag = botw::abi::call<const PaneTag*>(
            0x03c49d3cu, static_cast<LayoutPane*>(pane->pane), 0x1035d854u);
        if (!tag)
            continue;
        botw::GuestLocal<sead::SafeString> values(tag->value());
        botw::GuestLocal<sead::FixedSafeString<64>> token(0x1035d7e8u);
        s32 pos = 0;
        const s32 size = values->calcLength();
        while (pos < size) {
            s32 length = 0;
            const char* input = values->cstr();
            while (pos < size && input[pos] != ',') {
                if (length < token->mBufferSize - 1)
                    token->mBuffer[length++] = input[pos];
                ++pos;
            }
            ++pos;
            if (!length)
                continue;
            token->mBuffer[length] = '\0';
            auto* animation = botw::abi::call<void*>(
                0x03a307e4u, static_cast<ScreenLayout*>(pane->layout), token->cstr());
            if (!animation || hasAnimation(*animations, count, animation))
                continue;
            auto* dst = bufferEntry(*animations, count++);
            dst->animation = animation;
            dst->name = animationName(*pane, *token, heap);
        }
    }
    return count;
}

BOTW_EXPORT(0x03a3cf7c, &collectPanes);
BOTW_EXPORT(0x03a3d564, &gatherAnimations);
} // namespace uking::ui
