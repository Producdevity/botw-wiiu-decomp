#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02675894(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_03485f68(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_10106754;

namespace {
struct Owner {
    char unknown_0[0x24];
    void* second;
    void* first;
};
} // namespace

extern "C" void fn_02675b90(void* object) {
    void* first = ((Owner*)object)->first;
    if (first != 0) {
        fn_03485f68(first);
    }
    void* second = ((Owner*)object)->second;
    if (second != 0) {
        fn_03485f68(second);
    }
    fn_037b8284(object, &data_10106754, 0);
}

extern "C" void fn_026760ac(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_10106788[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026760b0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10106788;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104db22c;

extern "C" float data_104db230;

extern "C" float data_104db234;

extern "C" unsigned data_104db238;

extern "C" const float data_10106794;

extern "C" const float data_10106798;

extern "C" void fn_026760f0() {
    data_104db22c = 0;
    data_104db230 = data_10106794;
    data_104db234 = data_10106798;
    data_104db238 = 0x8004efu;
}

extern "C" bool fn_02676130(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026762a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026762b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026762bc(void*) { return false; }

extern "C" bool fn_026762c4(void*) { return false; }

extern "C" bool fn_026762cc(void* p) { return true; }

extern "C" bool fn_026762d4(void* p) { return false; }

extern "C" bool fn_026762dc(void* p) { return false; }

extern "C" bool fn_026762e4(void*) { return true; }

extern "C" void fn_026762ec(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02676448(const void* object) {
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

extern "C" void* fn_02676450(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02676470(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02676478(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c34c, data_1048c350, data_101066d8, Token,
                            data_10485ed8, data_10486e88, data_101066c8, Token, data_10485ed0,
                            data_10486d38, data_101066b8);

extern "C" bool fn_02676484(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
