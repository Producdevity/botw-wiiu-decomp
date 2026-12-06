#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0366fea8(void* object, unsigned flags);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0297b4f8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_0366fea8(static_cast<unsigned char*>(object) + 48, 2);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef void (*Action)(void*);

extern "C" void fn_03670228(void* object);

extern "C" void fn_0297b740(void* p) {
    fn_03670228((char*)p + 48);
    void* object = *(void**)p;
    ((Action)(*(void* const* const*)((char*)object + 232))[215])(object);
}

extern "C" unsigned char data_10172e34[];

extern "C" unsigned char data_10172e54[];

extern "C" unsigned char data_10172e3c[];

extern "C" unsigned char data_10172e48[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

struct Fn0297b83cSelf {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0297b83c(Fn0297b83cSelf* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10172e34;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10172e54;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10172e3c;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10172e48;
    }
    fn_030ea03c(self, &self->params[3], &key);
}

extern "C" bool fn_0297b944(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0297b950(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0297b95c(void* p) { return false; }

extern "C" bool fn_0297b964(void* p) { return true; }

extern "C" bool fn_0297b96c(void* p) { return false; }

extern "C" bool fn_0297b974(void* p) { return false; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0297b98c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0297b994(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0297b9b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0297b9bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e2c8, data_1048e2cc, data_10172e14, Token,
                            data_10485ed8, data_10486e88, data_10172e04, Token, data_10485ed0,
                            data_10486d38, data_10172df4);

extern "C" bool fn_0297b9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
