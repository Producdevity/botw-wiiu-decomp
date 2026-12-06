#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025918dc(void*, const void*);

extern "C" unsigned char data_10122358[];

extern "C" void* fn_02743284(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025918dc(storage, a);
    *(const void**)((char*)storage + 12) = data_10122358;
    *(unsigned*)((char*)storage + 188) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027432f0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02594ef8(void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10122340;

namespace {
struct SubobjectOwner {
    char unknown_0[0xBC];
    char member;
};
} // namespace

extern "C" void fn_02743354(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02594ef8(object);
    registration.second = &data_10263910;
    registration.first = &data_10122340;
    fn_030ea164(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0274344c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02743458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02743464(void*) { return false; }

extern "C" bool fn_0274346c(void*) { return false; }

extern "C" bool fn_02743474(void* p) { return true; }

extern "C" bool fn_0274347c(void* p) { return false; }

extern "C" bool fn_02743484(void* p) { return false; }

extern "C" bool fn_0274348c(void*) { return true; }

extern "C" void fn_02743494(void*) {}

extern "C" int fn_027434a4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027434ac(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027434cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027434d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048caec, data_1048caf0, data_10122330, Pointer,
                            data_1048b5e0, data_1048b5e4, data_10122320, Pointer, data_10485ed8,
                            data_10486e88, data_10122310, Pointer, data_10485ed0, data_10486d38,
                            data_10122300);

extern "C" bool fn_0274354c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
