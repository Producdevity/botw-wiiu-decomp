typedef int s32;

namespace {
struct Allocator {
    void** vtable;
};

struct AllocatorContext {
    char unknown_0[0x2C];
    Allocator* allocator;
};

struct ValueAllocTarget {
    char unknown_0[0xC];
    s32 value;
};
} // namespace

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

extern "C" void fn_03f41590(void* self) {
    ValueAllocTarget* object = static_cast<ValueAllocTarget*>(self);
    Allocator* allocator;
    if (object != 0 ||
        (allocator = (*(AllocatorContext**)fn_0434d168(data_1045cc14))->allocator,
         object = static_cast<ValueAllocTarget*>(
             reinterpret_cast<void* (*)(Allocator*, s32)>(allocator->vtable[5])(allocator, 0x40)),
         object != 0)) {
        object->value = 0;
    }
}
