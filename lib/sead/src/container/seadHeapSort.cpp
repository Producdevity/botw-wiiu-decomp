// The heap sort of sead::PtrArrayImpl, which is inlined for each element type.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"

namespace sead {

namespace {

/// Moves an element down until no child is greater. Positions start at 1.
template <typename T, typename Less>
void siftDown(T* elements, s32 size, s32 position, T value, const Less& less) {
    const auto twice = [](s32 n) { return static_cast<s32>(static_cast<u32>(n) * 2u); };
    for (s32 child = twice(position); child <= size; child = twice(position)) {
        if (child < size && less(elements[child - 1], elements[child]))
            ++child;
        if (!less(value, elements[child - 1]))
            break;
        elements[position - 1] = elements[child - 1];
        position = child;
    }
    elements[position - 1] = value;
}

template <typename T, typename Less> void heapSort(T* elements, s32 size, const Less& less) {
    for (s32 position = size / 2; position > 0; --position)
        siftDown(elements, size, position, T(elements[position - 1]), less);
    while (size > 1) {
        const T value = elements[size - 1];
        elements[size - 1] = elements[0];
        --size;
        siftDown(elements, size, 1, value, less);
    }
}

/// Indices that are sorted by a 16-bit key.
struct KeyedIndex {
    be<u16> mIndex;
    be<u16> mKey;
};
BOTW_CHECK_SIZE(KeyedIndex, 4);

struct KeyedIndexList {
    be<s32> mSize;
    KeyedIndex mElements[1];
};

[[maybe_unused]] void sortKeyedIndices(KeyedIndexList* list) {
    heapSort(list->mElements, list->mSize, [](const KeyedIndex& a, const KeyedIndex& b) {
        return static_cast<u16>(a.mKey) < static_cast<u16>(b.mKey);
    });
}

/// Objects that are sorted by ascending priority, and by descending distance within a priority.
struct DrawObject {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mPriority;
    be<f32> mDistance;
};
BOTW_CHECK_OFFSET(DrawObject, mPriority, 0x0c);

struct DrawObjectList {
    BOTW_PAD(0x00, 0x1c);
    gptr<gptr<DrawObject>> mObjects;
    BOTW_PAD(0x20, 0x04);
    be<s32> mSize;
};
BOTW_CHECK_OFFSET(DrawObjectList, mObjects, 0x1c);
BOTW_CHECK_OFFSET(DrawObjectList, mSize, 0x24);

[[maybe_unused]] void sortDrawObjects(DrawObjectList* list) {
    heapSort(static_cast<gptr<DrawObject>*>(list->mObjects), list->mSize,
             [](const DrawObject* a, const DrawObject* b) {
                 if (a->mPriority != b->mPriority)
                     return a->mPriority < b->mPriority;
                 return a->mDistance > b->mDistance;
             });
}

/// The callback returns a negative number if the first element is less than the second one.
[[maybe_unused]] void sortPtrArray(PtrArrayImpl* array, u32 compare) {
    heapSort(static_cast<gptr<void>*>(array->mPtrs), array->mPtrNum,
             [compare](const void* a, const void* b) {
                 return botw::abi::call<s32>(compare, a, b) < 0;
             });
}

} // namespace

BOTW_EXPORT(0x035be484, &sortKeyedIndices);
BOTW_EXPORT(0x03924c44, &sortKeyedIndices);
BOTW_EXPORT(0x0399cd70, &sortDrawObjects);
BOTW_EXPORT(0x03a4fcf8, &sortPtrArray);

} // namespace sead
