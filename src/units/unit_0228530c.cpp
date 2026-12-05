#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02284858(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02285360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0228536c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02285378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02285384(void* p) { return false; }

extern "C" bool fn_0228538c(void* p) { return false; }

extern "C" bool fn_02285394(void* p) { return true; }

extern "C" bool fn_0228539c(void* p) { return false; }

extern "C" bool fn_022853a4(void* p) { return false; }

extern "C" bool fn_022853ac(void* p) { return true; }

extern "C" void* fn_022853b8(void*, void*) { return 0; }

extern "C" int fn_022853c0(const void*) { return 0; }

extern "C" bool fn_022853c8(void* p) { return true; }

extern "C" void* fn_022853d0(const void*) { return 0; }

extern "C" bool fn_022853d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022853ec(void*) {}

extern "C" void* fn_022853f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022853f8(void*, const void*) { return true; }

extern "C" void fn_02285400(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02285460(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1048713c;

extern "C" RuntimeTag data_10489440;

extern "C" const RuntimeVTable data_1006c77c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1006c77c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10489440;
    if (data_1048713c == 0) {
        data_1048713c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02285474(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_022854b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489448, data_1048944c, data_1006c82c, Pointer,
                            data_104874b0, data_104874bc, data_1006c79c, Pointer, data_10485ed4,
                            data_10486d3c, data_1006c78c, Pointer, data_10485ed0, data_10486d38,
                            data_1006c77c);

extern "C" bool fn_022854c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
