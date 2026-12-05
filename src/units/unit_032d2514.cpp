#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_102a91a0[];

extern "C" unsigned char data_102c94ac[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0347339c(void*, int);

extern "C" void fn_032d160c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_102a91a0;
            (*(const void**)((char*)object + 12)) = table;
        }
        fn_0347339c((char*)object + 44, 2);
        {
            const void* const table2 = data_102c94ac;
            (*(const void**)((char*)object + 12)) = table2;
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_032d1678(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032d16d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1048713c;

extern "C" RuntimeTag data_10489440;

extern "C" const RuntimeVTable data_102a8fe0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102a8fe0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10489440;
    if (data_1048713c == 0) {
        data_1048713c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_032d16ec(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_032d1728(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a9334[];

extern "C" void* fn_032d173c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a9334;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d17a0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d17f4(void* p) { return true; }

extern "C" void fn_032d2510() {}

extern "C" bool fn_032d2568(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d2574(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d2580(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d258c(void* p) { return false; }

extern "C" bool fn_032d2594(void* p) { return false; }

extern "C" bool fn_032d259c(void* p) { return true; }

extern "C" bool fn_032d25a4(void* p) { return false; }

extern "C" bool fn_032d25ac(void* p) { return false; }

extern "C" bool fn_032d25b4(void* p) { return true; }

extern "C" void* fn_032d25c0(void*, void*) { return 0; }

extern "C" int fn_032d25c8(const void*) { return 0; }

extern "C" bool fn_032d25d0(void* p) { return true; }

extern "C" void* fn_032d25d8(const void*) { return 0; }

extern "C" bool fn_032d25e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d25f4(void*) {}

extern "C" void* fn_032d25f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d2600(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104895a0, data_104895a4, data_102a92e8, Token,
                            data_10485ed4, data_10486d3c, data_102a92d8, Token, data_10485ed0,
                            data_10486d38, data_102a92c8);

extern "C" bool fn_032d2608(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
