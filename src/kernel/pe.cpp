#include "pe.h"
#include "vga.h"
#include "string.h"
extern Terminal* g_term;
bool pe_is_valid(const uint8_t* d) {
    if (!d) return false;
    if (d[0]!='M' || d[1]!='Z') return false;
    uint32_t off = *(uint32_t*)(d+0x3C);
    if (d[off]!='P' || d[off+1]!='E' || d[off+2]!=0 || d[off+3]!=0) return false;
    return true;
}
uint32_t pe_get_entry(const uint8_t* d) {
    uint32_t off = *(uint32_t*)(d+0x3C);
    PeHeader* h = (PeHeader*)(d+off);
    PeOptHeader* o = (PeOptHeader*)(d+off+sizeof(PeHeader));
    (void)h;
    return o->entry_point;
}
bool pe_load(const uint8_t* d, uint32_t load_base) {
    if (!pe_is_valid(d)) return false;
    uint32_t off = *(uint32_t*)(d+0x3C);
    PeHeader* h = (PeHeader*)(d+off);
    PeOptHeader* o = (PeOptHeader*)(d+off+sizeof(PeHeader));
    PeSection* secs = (PeSection*)(d+off+sizeof(PeHeader)+h->opt_size);
    // Clear image
    memset((void*)load_base, 0, o->image_size);
    // Copy headers
    memcpy((void*)load_base, d, o->headers_size);
    // Copy sections
    for (int i=0;i<h->num_sections;i++) {
        uint32_t dst = load_base + secs[i].virtual_addr;
        uint32_t src = (uint32_t)d + secs[i].raw_ptr;
        uint32_t sz = secs[i].raw_size;
        if (sz > secs[i].virtual_size) sz = secs[i].virtual_size;
        memcpy((void*)dst, (void*)src, sz);
    }
    return true;
}
// Syscall for .exe programs: eax=1 -> print string in ebx, eax=2 -> exit
extern "C" void kontrast_syscall(uint32_t num, const char* str) {
    if (!g_term) return;
    if (num==1 && str) g_term->write(str);
}
int pe_run(const uint8_t* d) {
    uint32_t base = 0x400000; // Standard PE ImageBase
    if (!pe_load(d, base)) return -1;
    uint32_t entry = base + pe_get_entry(d);
    // Call entry: int (*entry)()
    typedef int (*EntryFn)();
    EntryFn fn = (EntryFn)entry;
    return fn();
}
// Built-in test .exe - a minimal PE that prints via syscall
// Compiled separately: see apps/hello.c -> hello.exe
void pe_list_test_exe() {
    if (g_term) g_term->write("  .exe support: PE loader ready\n  Try: run hello.exe\n");
}
