#include "botw/heap_manager.h"

extern "C" void fn_03178908(void*) {}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0317890c(void* storage);

extern "C" const unsigned char data_1028b360[];

extern "C" void* data_1046ce60;

extern "C" Disposer* data_1046ce64;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1028b360;
    }
};
} // namespace

extern "C" void* fn_03178b04(void* heap) {
    if (data_1046ce60 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xc8, heap, 4));
        data_1046ce64 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0317890c(instance);
        }
        data_1046ce60 = instance;
    }
    return data_1046ce60;
}

extern "C" int fn_03179e78(void* object) {
    *(int*)((char*)object + 8) = 0;
    *(int*)((char*)object + 12) = 0;
    return 1;
}

extern "C" void fn_03179e8c(void* p) { *(int*)((char*)p + 8) = 0; }

extern "C" void fn_03179e98(void* p) { *(int*)((char*)p + 8) = 0; }

extern "C" const float data_1028b33c;

extern "C" float fn_0317aed4(void* p) { return data_1028b33c; }

extern "C" const float data_1028b348;

extern "C" float fn_0317aee0(void* p) { return data_1028b348; }

extern "C" const float data_1028b34c;

extern "C" float fn_0317aeec(void* p) { return data_1028b34c; }

extern "C" const float data_1028b350;

extern "C" float fn_0317aef8(void* p) { return data_1028b350; }
