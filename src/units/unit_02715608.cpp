#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02714b00(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02714b54(void*, void*) { return true; }

extern "C" void fn_02714cf4(void*) {}

extern "C" unsigned char data_1011ba88[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02714cf8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011ba88;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_02714d48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02714d54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02714d60(void*) { return false; }

extern "C" bool fn_02714d68(void*) { return false; }

extern "C" bool fn_02714d70(void* p) { return true; }

extern "C" bool fn_02714d78(void* p) { return false; }

extern "C" bool fn_02714d80(void* p) { return false; }

extern "C" bool fn_02714d88(void*) { return true; }

extern "C" void fn_02714d90(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02714da0(const void* object) {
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

extern "C" void* fn_02714da8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02714dc8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02714dd0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c87c, data_1048c880, data_1011ba50, Token,
                            data_10485ed8, data_10486e88, data_1011ba40, Token, data_10485ed0,
                            data_10486d38, data_1011ba30);

extern "C" bool fn_02714ddc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_02714f3c(void* p) { return true; }

extern "C" unsigned char data_1011bc24[];

extern "C" unsigned char data_1011bc34[];

extern "C" unsigned char data_1011bc44[];

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0271529c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1011bc34;
            key.string = (const char*)data_1011bc24;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011bc44;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_027156bc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02715724(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_02715884(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02715890(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0271589c(void* p) { return false; }

extern "C" bool fn_027158a4(void* p) { return false; }

extern "C" bool fn_027158ac(void* p) { return true; }

extern "C" bool fn_027158b4(void* p) { return false; }

extern "C" bool fn_027158bc(void* p) { return true; }

extern "C" int fn_02715b6c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02715b74(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02715b94(void*, const void*) { return false; }

extern "C" void fn_02715b9c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02715c64(void* p) { return false; }

extern "C" bool fn_02715c6c(void* p) { return false; }
