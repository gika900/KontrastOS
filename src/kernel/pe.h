#pragma once
#include <stdint.h>
// KontrastOS PE (.exe) Loader
struct PeDosHeader { char magic[2]; uint16_t last_page; uint16_t pages; uint16_t reloc; uint16_t header_size; uint16_t min_alloc; uint16_t max_alloc; uint16_t ss; uint16_t sp; uint16_t checksum; uint16_t ip; uint16_t cs; uint16_t reloc_table; uint16_t overlay; uint8_t reserved[32]; uint32_t pe_offset; } __attribute__((packed));
struct PeHeader { char sig[4]; uint16_t machine; uint16_t num_sections; uint32_t timestamp; uint32_t sym_table; uint32_t num_syms; uint16_t opt_size; uint16_t characteristics; } __attribute__((packed));
struct PeOptHeader { uint16_t magic; uint8_t linker_major; uint8_t linker_minor; uint32_t code_size; uint32_t init_data_size; uint32_t uninit_data_size; uint32_t entry_point; uint32_t base_of_code; uint32_t base_of_data; uint32_t image_base; uint32_t section_align; uint32_t file_align; uint16_t os_major; uint16_t os_minor; uint16_t img_major; uint16_t img_minor; uint16_t sub_major; uint16_t sub_minor; uint32_t win32_ver; uint32_t image_size; uint32_t headers_size; uint32_t checksum; uint16_t subsystem; uint16_t dll_chars; uint32_t stack_reserve; uint32_t stack_commit; uint32_t heap_reserve; uint32_t heap_commit; uint32_t loader_flags; uint32_t num_data_dirs; } __attribute__((packed));
struct PeSection { char name[8]; uint32_t virtual_size; uint32_t virtual_addr; uint32_t raw_size; uint32_t raw_ptr; uint32_t reloc_ptr; uint32_t line_ptr; uint16_t num_reloc; uint16_t num_lines; uint32_t chars; } __attribute__((packed));
bool pe_is_valid(const uint8_t* data);
uint32_t pe_get_entry(const uint8_t* data);
bool pe_load(const uint8_t* data, uint32_t load_base);
int pe_run(const uint8_t* data);
void pe_list_test_exe();
