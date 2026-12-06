extern "C" bool fn_030b8f60(void* p) { return true; }

extern "C" int fn_030b8f68(int value, int index, int count) { return count; }

extern "C" bool fn_030b8f70(void* p) { return false; }

extern "C" bool fn_030b8f78(void* p) { return false; }

namespace {
struct ValuePairInitTarget {
    const void* vtable;
    int first;
    int second;
    int third;
};
} // namespace

extern "C" unsigned char data_1027a8b8[];

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_030b8f84(void* memory, int first, int second) {
    ValuePairInitTarget* object = static_cast<ValuePairInitTarget*>(memory);
    if (object != 0 || (object = static_cast<ValuePairInitTarget*>(fn_0308e578(0x10U))) != 0) {
        object->first = first;
        object->second = second;
        object->vtable = data_1027a8b8;
        object->third = 0;
    }
}

extern "C" bool fn_030b9318(void* p) { return true; }

extern "C" void fn_030b9320(void* p) { *(int*)((char*)p + 12) = 0; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030b9384(unsigned* destination, unsigned value) { *destination = value; }

extern "C" void fn_030b93dc(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_030b946c(void* self) {
    void** first = *(void***)((char*)self + 0);
    (*(void (**)(void**, void**))((char*)*first + 0xE4))(first, *(void***)((char*)self + 4));
    void** second = *(void***)((char*)self + 4);
    (*(void (**)(void**))((char*)*second + 0x34))(*(void***)((char*)self + 4));
}

extern "C" void fn_030b97f8(void*, void*);

struct MutexOwner;

extern "C" void fn_030bb7f0(MutexOwner*);

extern "C" void fn_030bb7f8(MutexOwner*);

extern "C" struct MutexOwner data_1054a4b0;

extern "C" void fn_030bae28(void* object, void* context) {
    fn_030bb7f0(&data_1054a4b0);
    fn_030b97f8(object, context);
    fn_030bb7f8(&data_1054a4b0);
}
