#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02dc6c40(void* storage);

extern "C" const unsigned char data_101ebd94[];

extern "C" void* data_1046407c;

extern "C" Disposer* data_10464080;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101ebd94;
    }
};
} // namespace

extern "C" void* fn_02dc6d7c(void* heap) {
    if (data_1046407c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xec, heap, 4));
        data_10464080 = new (memory + 8) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02dc6c40(instance);
        }
        data_1046407c = instance;
    }
    return data_1046407c;
}

extern "C" void fn_02dc6f98(void*);

extern "C" void fn_0307104c(void);

extern "C" void fn_032bd308(void*);

namespace {
struct FlagMemberResetTarget {
    char unknown_0[0x18];
    unsigned char flag_18;
    unsigned char flag_19;
    char unknown_1a[0x5A];
    char member[1];
};
} // namespace

extern "C" void fn_02dc705c(void* object) {
    FlagMemberResetTarget* view = static_cast<FlagMemberResetTarget*>(object);
    view->flag_18 = 0;
    view->flag_19 = 0;
    fn_032bd308(view->member);
    fn_02dc6f98(object);
    fn_0307104c();
}

extern "C" void fn_032bd490(int);

extern "C" void fn_02dc882c(int value) { fn_032bd490(value + 116); }
