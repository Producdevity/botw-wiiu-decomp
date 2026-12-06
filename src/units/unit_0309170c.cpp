#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" unsigned char data_1027b05c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030be524(void*, unsigned);

extern "C" void fn_0308f2c0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        if (((char*)object + 44) != 0) {
            {
                const void* const table = data_1027b05c;
                (*(const void**)((char*)object + 364)) = table;
            }
            fn_030be524((char*)object + 44, 0);
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_10549628[];

extern "C" void fn_0308f090(void*);

namespace {
struct DelegateVtable {
    char unknown_0[44];
    int (*notify)(void*, int);
};
struct DelegateBase {
    char unknown_0[12];
    DelegateVtable* vtable;
};
struct DelegateNotifyTarget {
    char unknown_0[32];
    DelegateBase* delegate;
    unsigned char enabled;
};
} // namespace

extern "C" void fn_0308f3f0(void* object, int value) {
    DelegateBase* delegate;

    if (static_cast<DelegateNotifyTarget*>(object)->enabled &&
        static_cast<DelegateNotifyTarget*>(object)->delegate) {
        fn_0308f090(data_10549628);
        delegate = static_cast<DelegateNotifyTarget*>(object)->delegate;
        delegate->vtable->notify(delegate, value);
    }
}

extern "C" void fn_0308f74c(void* p, unsigned v) { *(unsigned*)((char*)p + 40) = v; }

extern "C" void fn_0308f7b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_0308fca8(void* p) { return *(float*)((char*)p + 4); }

extern "C" float fn_0308fcb0(void* p) { return *(float*)((char*)p + 8); }

extern "C" void fn_03090b0c(void* p, unsigned char v) { *((unsigned char*)p + 48) = v; }

extern "C" void fn_030914e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1048622c;

extern "C" RuntimeTag data_10490e38;

extern "C" const RuntimeVTable data_1025e79c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1025e79c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490e38;
    if (data_1048622c == 0) {
        data_1048622c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03091800(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
