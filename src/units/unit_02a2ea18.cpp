#include "botw/heap_manager.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" const float data_10187fb0;

extern "C" float fn_02a2bbbc(void* p) { return data_10187fb0; }

extern "C" int fn_02a2bbc8() { return 0; }

extern "C" int fn_02a2bbd0() { return 10; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a2bbd8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02a2bd70(void* storage);

extern "C" const unsigned char data_10188398[];

extern "C" void* data_10463798;

extern "C" Disposer* data_1046379c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10188398;
    }
};
} // namespace

extern "C" void* fn_02a2c034(void* heap) {
    if (data_10463798 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x338, heap, 4));
        data_1046379c = new (memory + 12) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02a2bd70(instance);
        }
        data_10463798 = instance;
    }
    return data_10463798;
}

extern "C" unsigned char fn_02a2c0d4(void* p) { return *((unsigned char*)p + 476); }

namespace {
struct Object {
    unsigned char unknown_0[480];
    int value;
};
} // namespace

extern "C" int fn_030b0964(void*, int);

extern "C" int fn_02a2c0dc(void* object) {
    Object* self = (Object*)object;
    int snapshot = self->value;
    if (snapshot == 0 || fn_030b0964(&snapshot, 4) == 2) {
        return 0;
    }
    return self->value;
}

extern "C" void* fn_02a2c3f8(void* p) { return (char*)p + 484; }

extern "C" void* fn_02a2c400(void* p) { return (char*)p + 500; }

extern "C" float fn_02a2c408(const float* values) { return values[136]; }

extern "C" float fn_02a2c410(void* p) { return *(float*)((char*)p + 516); }

extern "C" void fn_0340942c(void*, void*);

extern "C" unsigned fn_0340a8ac(void*);

extern "C" void* data_1046f428;

extern "C" void fn_02a2c418(int base) {
    if (fn_0340a8ac(data_1046f428) == 0) {
        fn_0340942c(data_1046f428, (void*)(base + 0x1DC));
    }
}

extern "C" void fn_02a391ac(int value, int result);

extern "C" void fn_02a2c540(int value, int index) { fn_02a391ac(value + 556, index); }

extern "C" void fn_02a396b8(int value, int result);

extern "C" void fn_02a2c548(int value, int index) { fn_02a396b8(value + 556, index); }

extern "C" void fn_02a38cec(int value, int result);

extern "C" void fn_02a2c600(int value, int index) { fn_02a38cec(value + 556, index); }

struct Opaque_02a2d920 {
    unsigned char unknown_0[468];
    unsigned int value;
};

extern "C" bool fn_02a2d920(const Opaque_02a2d920* object, unsigned int value) {
    return object->value == value;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a2f4ac(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02a2f580(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
