extern "C" void* fn_03ea8668(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_03ea8678(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03ea8c8c(void* p, int i) { return *(char**)((char*)p + 0) + i * 24; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03ea8c9c(const unsigned* value) { return *value; }

extern "C" int fn_03ea8db0(void* object, int value) {
    return *(int*)(*(char**)object + (value << 2));
}

extern "C" bool fn_03ea96a0(char* self, int value) { return value <= *(int*)(self + 4) - 1; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03ea9940(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03ea9948(unsigned* destination, unsigned value) { *destination = value; }

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator {
    void** vtable;
};

struct ThreadContext {
    char unknown_0[0x2C];
    Allocator* allocator;
};
} // namespace

extern "C" void fn_03eafa60(int first, int count) {
    ThreadContext* context = reinterpret_cast<ThreadContext*>(*fn_0434d168(data_1045cc14));
    Allocator* allocator = context->allocator;

    ((int (*)(Allocator*, int, int))allocator->vtable[7])(allocator, first, count);
}

extern "C" unsigned fn_03eafad8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03eafae0(void* context, unsigned value1) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = value1;
    }
    return context;
}

extern "C" unsigned char fn_03eafb24(void* p) { return *((unsigned char*)p + 0); }

extern "C" unsigned fn_03eafc14(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" int fn_03eafc1c(void* object, int value) { return (*(int*)object) + value; }

extern "C" void* fn_03eafc28(void* context, unsigned value1) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = value1;
    }
    return context;
}

extern "C" void* fn_03eafc6c(void* p, int i) { return *(char**)((char*)p + 0) + i * 40; }

extern "C" void* fn_03eafc7c(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_03eafc8c(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" unsigned char fn_03eafcb4(void* p) { return *((unsigned char*)p + 0); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03eb0134(const unsigned* value) { return *value; }

extern "C" unsigned char fn_03eb0450(void* p) { return *((unsigned char*)p + 0); }

extern "C" void* fn_03eb0458(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_03eb0468(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03eb0634(const unsigned* value) { return *value; }

extern "C" void* fn_03eb063c(void* p, int i) { return *(char**)((char*)p + 0) + i * 32; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03eb064c(const unsigned* value) { return *value; }

extern "C" void* fn_03eb0654(void* p, int i) { return *(char**)((char*)p + 0) + i * 24; }

extern "C" int fn_03eb0664(void* object, int value) {
    return *(int*)(*(char**)object + (value << 3));
}

extern "C" int fn_03eb0674(void* object, int value) {
    return *(int*)(*(char**)object + (value << 3) + 4);
}

extern "C" int fn_03e727d0(void*, unsigned int);

extern "C" int fn_03eb0688(void* table, unsigned int key) { return fn_03e727d0(table, key); }

extern "C" void* fn_03eb0968(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" int fn_03eb0a84(void* object, int value) {
    return *(int*)(*(char**)object + (value << 2));
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03eb0a94(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03eb0b58(const unsigned* value) { return *value; }

extern "C" void* fn_03eb0b60(void* p, int i) { return *(char**)((char*)p + 0) + i * 24; }

extern "C" bool fn_03eb1280(char* self, int value) { return value <= *(int*)(self + 4) - 1; }

extern "C" unsigned fn_03eb13c0(void* p) { return *(unsigned*)((char*)p + 4); }
