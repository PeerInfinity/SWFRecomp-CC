#pragma once

// amf_lso.h — the .sol (local shared object) container, its storage key, and
// the harness's on-disk store. VM-agnostic: AVM1 (avm1_amf.c) and AVM2
// (avm2_amf.c) serialize their own AMF0 / AMF3 bodies and share the rest.
// Implemented in amf_packet.c. Separate from amf_packet.h because avm2_amf.c
// has its own type named AmfBuf.
//
// File layout (big-endian), as Flash Player writes it:
//   00 BF                              file marker
//   u32 length                         bytes after this field
//   "TCSO" 00 04 00 00 00 00
//   u16 name_len, name                 last '/'-component of the object's name
//   00 00 00
//   u8  format                         0 = AMF0 body, 3 = AMF3 body
//   body: { name, value, 00 } ...      no enclosing object, no terminator

#include <stddef.h>

#define AMF_LSO_FORMAT_AMF0 0
#define AMF_LSO_FORMAT_AMF3 3
#define AMF_LSO_KEY_MAX 1024

// Whole .sol file for a body; malloc'd (caller frees). `name` may be a full
// storage key: only its last path component is written.
unsigned char* amf_lso_build(const char* name, int format,
                             const unsigned char* body, size_t body_len,
                             size_t* out_len);

// Size of that file without building it.
size_t amf_lso_file_size(const char* name, size_t body_len);

// Locate the body inside a .sol file (points into p). 0 = not a .sol file.
int amf_lso_parse(const unsigned char* p, size_t n, int* format,
                  const unsigned char** body, size_t* body_len);

// Storage key "host/localPath/name" for getLocal(name, localPath, secure) from
// a movie at `url`; 0 when Flash refuses to create the object. local_path NULL
// = not given. `split_localhost`: a movie served over the network from
// localhost is stored under "#localhost", apart from local files' "localhost".
int amf_so_full_key(const char* url, const char* name, const char* local_path,
                    int secure, int split_localhost, char* out, size_t out_cap);

// Test-harness store: a directory named by the SWF_SO_STORE_DIR environment
// variable, one file per key (the key percent-encoded). Without the variable,
// and in every browser build, all of these are inert and shared objects live
// only in memory.
int amf_so_store_enabled(void);
unsigned char* amf_so_store_load(const char* key, size_t* out_len);   // malloc'd or NULL
int amf_so_store_put(const char* key, const unsigned char* bytes, size_t len);
void amf_so_store_remove(const char* key);
