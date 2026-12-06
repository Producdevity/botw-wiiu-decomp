#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02857880(void* object, unsigned flags);

extern "C" void fn_0285505c(void* object, unsigned flags) {
    teardown::destroy<fn_02857880, 0, 0>(object, flags);
}

extern "C" unsigned data_104e988c;

extern "C" float data_104e9890;

extern "C" float data_104e9894;

extern "C" unsigned data_104e9898;

extern "C" const float data_10146d7c;

extern "C" const float data_10146d80;

extern "C" void fn_0285556c() {
    data_104e988c = 0;
    data_104e9890 = data_10146d7c;
    data_104e9894 = data_10146d80;
    data_104e9898 = 0x8004efu;
}

extern "C" bool fn_028555ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_028555f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02855634(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02855784(void* p) { return false; }

extern "C" bool fn_0285578c(void* p) { return false; }

extern "C" bool fn_02855794(void* p) { return true; }

extern "C" bool fn_0285579c(void* p) { return false; }

extern "C" bool fn_028557a4(void* p) { return false; }

extern "C" bool fn_028557ac(void* p) { return true; }

extern "C" int fn_02855c74(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02855c7c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02855c9c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02855ca4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02855d28(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d6d8, data_1048d6dc, data_10146d10, Pointer,
                            data_1048d6d0, data_1048d6d4, data_10146d00, Pointer, data_10485ed8,
                            data_10486e88, data_10146cf0, Pointer, data_10485ed0, data_10486d38,
                            data_10146ce0);

extern "C" bool fn_02855d64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
