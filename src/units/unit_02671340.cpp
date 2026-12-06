#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02670aa4(void*) {}

extern "C" bool fn_02670c04(void* p) { return true; }

namespace {
struct Object {
    char unknown_0[0x3C];
    unsigned char flag;
};
} // namespace

extern "C" void fn_02670d08(void*);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_10105884;

extern "C" void fn_02670dc8(void* object) {
    if (((Object*)object)->flag == 0) {
        fn_02670d08(object);
    }
    fn_037b8284(object, &data_10105884, 0);
}

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_1010589c;

extern "C" void fn_02670ed0(void* object) {
    if (((Object*)object)->flag == 0) {
        fn_02670d08(object);
    }
    fn_037b8284(object, &data_1010589c, 0);
}

extern "C" void fn_02670c0c(void* object);

extern "C" void fn_02671288(void* object);

extern "C" void fn_026712b4(void* object) {
    __schedule_barrier();
    fn_02670c0c(object);
    fn_02671288(object);
}

extern "C" unsigned char data_10105904[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_026712e8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10105904;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" void fn_02671328(void*, int* out, void*, void*, void*, int* in) {
    if (*in != -1)
        *out = 0;
}

extern "C" bool fn_026713d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026713e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026713ec(void* p) { return false; }

extern "C" bool fn_026713f4(void* p) { return false; }

extern "C" bool fn_026713fc(void* p) { return true; }

extern "C" bool fn_02671404(void* p) { return false; }

extern "C" bool fn_0267140c(void* p) { return false; }

extern "C" bool fn_02671414(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0267142c(const void* object) {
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

extern "C" void* fn_02671434(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02671454(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267145c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c31c, data_1048c320, data_10105844, Token,
                            data_10485ed8, data_10486e88, data_1010580c, Token, data_10485ed0,
                            data_10486d38, data_101057fc);

extern "C" bool fn_02671468(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
