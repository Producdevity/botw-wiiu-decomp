#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" unsigned fn_028901fc(void* p) { return *(unsigned*)(*(char**)((char*)p + 72) + 0); }

extern "C" unsigned fn_02890208(void* p) { return *(unsigned*)(*(char**)((char*)p + 76) + 0); }

extern "C" unsigned fn_02890214(void* p) { return *(unsigned*)(*(char**)((char*)p + 80) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028902a0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028902f4(void* p) { return true; }

extern "C" bool fn_028906fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0289084c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02890858(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02890864(void* p) { return false; }

extern "C" bool fn_0289086c(void* p) { return false; }

extern "C" bool fn_02890874(void* p) { return true; }

extern "C" bool fn_0289087c(void* p) { return false; }

extern "C" bool fn_02890884(void* p) { return false; }

extern "C" bool fn_0289088c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02890a34(const void* object) {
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

extern "C" void* fn_02890a3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02890a5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02890a64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d928, data_1048d92c, data_1014f590, Token,
                            data_10485ed8, data_10486e88, data_1014f580, Token, data_10485ed0,
                            data_10486d38, data_1014f570);

extern "C" bool fn_02890a70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02890bb8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02890c0c(void* p) { return true; }

extern "C" unsigned char data_1014f768[];

extern "C" unsigned char data_1014f774[];

extern "C" unsigned char data_1014f788[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02890e2c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1014f774;
            key.string = (const char*)data_1014f768;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014f788;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104ec240;

extern "C" float data_104ec244;

extern "C" float data_104ec248;

extern "C" unsigned data_104ec24c;

extern "C" const float data_1014f794;

extern "C" const float data_1014f798;

extern "C" void fn_02890ec0() {
    data_104ec240 = 0;
    data_104ec244 = data_1014f794;
    data_104ec248 = data_1014f798;
    data_104ec24c = 0x8004efu;
}

extern "C" bool fn_02890f00(void* p) { return false; }

extern "C" bool fn_02890f08(void* p) { return false; }

extern "C" bool fn_02890f10(void* p) { return true; }

extern "C" bool fn_02890f18(void* p) { return false; }

extern "C" bool fn_02890f20(void* p) { return false; }

extern "C" bool fn_02890f28(void* p) { return true; }

extern "C" int fn_02890f40(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02890f48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02890f68(void*, const void*) { return false; }

extern "C" void fn_02890f70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
