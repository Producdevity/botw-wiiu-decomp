#include "botw/ghs_intrinsics.h"

typedef float f32;

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" f32 data_101abd38;

namespace {
struct LockValueOwner {
    unsigned char unknown_0[0x24];
    unsigned char lock[0xB8];
    f32 value;
};
} // namespace

extern "C" void fn_02b1c518(void* object_ptr) {
    LockValueOwner* object = static_cast<LockValueOwner*>(object_ptr);
    void* lock = object->lock;
    fn_030bb668(lock);
    object->value = data_101abd38;
    fn_030bb69c(lock);
}

extern "C" void* data_10463c64;

extern "C" void* data_10463c60;

extern "C" void fn_02b1c77c() {
    if (data_10463c64) {
        void* p = data_10463c64;
        data_10463c64 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_10463c60) {
            void* q = data_10463c60;
            (*(void (**)(void*, int))(*(char**)((char*)q + 224) + 12))(q, 3);
        }
        data_10463c60 = 0;
    }
}

extern "C" bool fn_0378da88(void* handle);

namespace {

struct Entry {
    unsigned char unknown_0[16];
};

typedef char EntrySize[sizeof(Entry) == 16 ? 1 : -1];

template <typename T, int N> struct SafeArray {
    T buffer[N];
    T& operator[](int index) {
        if (static_cast<unsigned int>(index) < N)
            return buffer[index];
        return buffer[0];
    }
};

struct Owner {
    unsigned char unknown_0[0x14];
    unsigned char handle[12];
    void* active;
    unsigned char unknown_24[0x6c - 0x24];
    SafeArray<Entry, 3> entries;
};

} // namespace

static bool isReady(Owner* owner) { return owner->active != 0 && fn_0378da88(owner->handle); }

extern "C" void* fn_02b1c92c(void* context, unsigned int index) {
    Owner* owner = static_cast<Owner*>(context);
    const unsigned int slot = index;
    __schedule_barrier();
    if (!isReady(owner))
        return 0;
    if (slot >= 3)
        return 0;
    return &owner->entries[slot];
}

extern "C" void fn_02b1ce30(int, int, int);

extern "C" void fn_02b1cedc(int value, int index) { fn_02b1ce30(value, index, 1); }

extern "C" void fn_02b1cee4(int value, int index) { fn_02b1ce30(value, index, 0); }
