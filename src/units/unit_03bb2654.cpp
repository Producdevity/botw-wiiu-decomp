#include "botw/heap_manager.h"

extern "C" void* data_1047f05c;

namespace {
struct Instance {
    unsigned char unknown_0[0x1C];
    void* member;
};
} // namespace

extern "C" void* fn_03bb14c0(void) {
    if (data_1047f05c != 0) {
        return static_cast<Instance*>(data_1047f05c)->member;
    }
    return data_1047f05c;
}

namespace {
struct Singleton {
    char unknown_0[0x20];
    void* member;
};
} // namespace

extern "C" void* data_1047f05c;

extern "C" void* fn_03bb14d8(void) {
    if (data_1047f05c != 0) {
        return ((Singleton*)data_1047f05c)->member;
    }
    return data_1047f05c;
}

namespace {
struct Holder {
    char unknown_0[0x28];
    void* field_28;
};
} // namespace

extern "C" void* fn_03bb1520(void) {
    Holder* holder = (Holder*)data_1047f05c;
    if (holder != 0) {
        return holder->field_28;
    }
    return data_1047f05c;
}

extern "C" void fn_03bb35c4(int);

extern "C" void fn_03bb163c(void* object) { fn_03bb35c4(*(int*)((char*)object + 24)); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03bb1eac(void* storage);

extern "C" const unsigned char data_103c8d60[];

extern "C" void* data_1047f064;

extern "C" Disposer* data_1047f068;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_103c8d60;
    }
};
} // namespace

extern "C" void* fn_03bb1fa4(void* heap) {
    if (data_1047f064 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x60, heap, 4));
        data_1047f068 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03bb1eac(instance);
        }
        data_1047f064 = instance;
    }
    return data_1047f064;
}

extern "C" float fn_03bb25a8(void* p) { return *(float*)((char*)p + 36); }

extern "C" float fn_03bb25b0(void* p) { return *(float*)((char*)p + 56); }
