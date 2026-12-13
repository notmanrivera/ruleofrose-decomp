// SHA-1, only to check that the ELF given with --elf is the one the
// decomp matches (tools and docs name it by its SHA-1).
#ifndef ROR_SHA1_H
#define ROR_SHA1_H
#include <stddef.h>
#include <stdint.h>
#include <string>
namespace ror {
std::string sha1_hex(const void *data, size_t size);
}
#endif
