#include "botw/abi.h"

#include <cstdio>
#include <cstdlib>

extern "C" {

uint8_t* botw_guest_mem = nullptr;
uint32_t botw_guest_sp = 0;
uint32_t botw_guest_strpool_cur = 0x7FEE0000u;

namespace {
BotwExternalHandler g_external_handler = nullptr;
}

void botw_bind_runtime(uint8_t* guest_mem, uint32_t init_sp, BotwExternalHandler handler) {
    botw_guest_mem = guest_mem;
    botw_guest_sp = init_sp;
    botw_guest_strpool_cur = 0x7FEE0000u;
    g_external_handler = handler;
}

void botw_invoke_external(uint32_t target, BotwCallArgs* args, bool is_tail) {
    if (g_external_handler) {
        g_external_handler(target, args, is_tail);
        return;
    }
    std::fprintf(stderr, "botw_invoke_external: no handler bound for 0x%08x\n", target);
    std::abort();
}

const BotwExportEntry* botw_get_exports(size_t* out_count) {
    const auto& reg = botw::abi::registry();
    if (out_count)
        *out_count = reg.size();
    return reg.empty() ? nullptr : reg.data();
}

} // extern "C"
