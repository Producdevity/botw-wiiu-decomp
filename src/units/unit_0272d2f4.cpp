#include "botw/virtual_child_forwarding.h"

extern "C" bool fn_0272d240(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0272d27c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0272d2b8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned data_104e1950;

extern "C" float data_104e1954;

extern "C" float data_104e1958;

extern "C" unsigned data_104e195c;

extern "C" const float data_1011f2e8;

extern "C" const float data_1011f2ec;

extern "C" void fn_0272d2f4() {
    data_104e1950 = 0;
    data_104e1954 = data_1011f2e8;
    data_104e1958 = data_1011f2ec;
    data_104e195c = 0x8004efu;
}
