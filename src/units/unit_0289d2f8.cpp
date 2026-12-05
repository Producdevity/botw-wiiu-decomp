#include "botw/virtual_child_forwarding.h"

extern "C" bool fn_0289d280(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0289d2bc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" unsigned data_104ec594;

extern "C" float data_104ec598;

extern "C" float data_104ec59c;

extern "C" unsigned data_104ec5a0;

extern "C" const float data_10152420;

extern "C" const float data_10152424;

extern "C" void fn_0289d2f8() {
    data_104ec594 = 0;
    data_104ec598 = data_10152420;
    data_104ec59c = data_10152424;
    data_104ec5a0 = 0x8004efu;
}
