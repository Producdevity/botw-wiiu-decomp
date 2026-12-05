#include "botw/virtual_child_forwarding.h"

extern "C" bool fn_028eb45c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_028eb498(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" unsigned data_104ef480;

extern "C" float data_104ef484;

extern "C" float data_104ef488;

extern "C" unsigned data_104ef48c;

extern "C" const float data_1015c934;

extern "C" const float data_1015c938;

extern "C" void fn_028eb4d4() {
    data_104ef480 = 0;
    data_104ef484 = data_1015c934;
    data_104ef488 = data_1015c938;
    data_104ef48c = 0x8004efu;
}
