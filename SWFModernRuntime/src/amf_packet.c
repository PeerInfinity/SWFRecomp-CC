// amf_packet.c — AMF0 remoting-packet framing (see amf_packet.h).
//
// No VM types appear here on purpose: AVM1's NetConnection.call (avm1_amf.c)
// serializes its own AMF0 values and hands the byte ranges over, and AVM2's
// NetConnection will do the same.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <amf_lso.h>
#include <amf_packet.h>

void amf_buf_init(AmfBuf* b)
{
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
}

void amf_buf_free(AmfBuf* b)
{
	free(b->data);
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
}

void amf_buf_put(AmfBuf* b, const void* p, size_t n)
{
	if (n == 0) return;
	if (b->len + n > b->cap)
	{
		size_t nc = b->cap ? b->cap * 2 : 64;
		while (nc < b->len + n) nc *= 2;
		unsigned char* g = (unsigned char*) realloc(b->data, nc);
		if (g == NULL) return;   // out of memory: drop the append, stay consistent
		b->data = g;
		b->cap = nc;
	}
	memcpy(b->data + b->len, p, n);
	b->len += n;
}

void amf_buf_u8(AmfBuf* b, unsigned v)
{
	unsigned char c = (unsigned char) (v & 0xFF);
	amf_buf_put(b, &c, 1);
}

void amf_buf_u16be(AmfBuf* b, unsigned v)
{
	unsigned char c[2];
	c[0] = (unsigned char) ((v >> 8) & 0xFF);
	c[1] = (unsigned char) (v & 0xFF);
	amf_buf_put(b, c, 2);
}

void amf_buf_u32be(AmfBuf* b, unsigned long v)
{
	unsigned char c[4];
	c[0] = (unsigned char) ((v >> 24) & 0xFF);
	c[1] = (unsigned char) ((v >> 16) & 0xFF);
	c[2] = (unsigned char) ((v >> 8) & 0xFF);
	c[3] = (unsigned char) (v & 0xFF);
	amf_buf_put(b, c, 4);
}

void amf_buf_f64be(AmfBuf* b, double d)
{
	unsigned char c[8];
	unsigned long long bits;
	memcpy(&bits, &d, 8);
	for (int i = 0; i < 8; i++)
		c[i] = (unsigned char) ((bits >> (56 - 8 * i)) & 0xFF);
	amf_buf_put(b, c, 8);
}

void amf_buf_short_str(AmfBuf* b, const char* s, size_t n)
{
	if (n > 65535) n = 65535;
	amf_buf_u16be(b, (unsigned) n);
	amf_buf_put(b, s, n);
}

void amf_packet_build(AmfBuf* out, unsigned version,
                      const AmfPacketHeader* headers, size_t header_count,
                      const AmfPacketMessage* messages, size_t message_count)
{
	amf_buf_u16be(out, version);
	amf_buf_u16be(out, (unsigned) header_count);
	for (size_t i = 0; i < header_count; i++)
	{
		amf_buf_short_str(out, headers[i].name, strlen(headers[i].name));
		amf_buf_u8(out, headers[i].must_understand ? 1 : 0);
		amf_buf_u32be(out, (unsigned long) headers[i].value_len);
		amf_buf_put(out, headers[i].value, headers[i].value_len);
	}
	amf_buf_u16be(out, (unsigned) message_count);
	for (size_t i = 0; i < message_count; i++)
	{
		amf_buf_short_str(out, messages[i].target, strlen(messages[i].target));
		amf_buf_short_str(out, messages[i].response, strlen(messages[i].response));
		amf_buf_u32be(out, (unsigned long) messages[i].body_len);
		amf_buf_put(out, messages[i].body, messages[i].body_len);
	}
}

// --- response parsing ---

typedef struct
{
	const unsigned char* p;
	size_t n;
	size_t pos;
	int bad;
} PktRd;

static unsigned pk_u16(PktRd* r)
{
	if (r->pos + 2 > r->n) { r->bad = 1; return 0; }
	unsigned v = ((unsigned) r->p[r->pos] << 8) | r->p[r->pos + 1];
	r->pos += 2;
	return v;
}

static unsigned long pk_u32(PktRd* r)
{
	if (r->pos + 4 > r->n) { r->bad = 1; return 0; }
	unsigned long v = ((unsigned long) r->p[r->pos] << 24)
	                | ((unsigned long) r->p[r->pos + 1] << 16)
	                | ((unsigned long) r->p[r->pos + 2] << 8)
	                | (unsigned long) r->p[r->pos + 3];
	r->pos += 4;
	return v;
}

static const unsigned char* pk_bytes(PktRd* r, size_t n)
{
	if (r->pos + n > r->n) { r->bad = 1; return NULL; }
	const unsigned char* q = r->p + r->pos;
	r->pos += n;
	return q;
}

int amf_packet_parse(const unsigned char* p, size_t n,
                     AmfPacketMsgFn msg_fn, void* user)
{
	PktRd r;
	r.p = p; r.n = n; r.pos = 0; r.bad = 0;

	(void) pk_u16(&r);                 // version
	unsigned hcount = pk_u16(&r);
	for (unsigned i = 0; i < hcount && !r.bad; i++)
	{
		unsigned name_len = pk_u16(&r);
		(void) pk_bytes(&r, name_len);
		if (r.pos + 1 > r.n) { r.bad = 1; break; }
		r.pos += 1;                    // must_understand
		unsigned long vlen = pk_u32(&r);
		(void) pk_bytes(&r, (size_t) vlen);
	}
	if (r.bad) return 0;

	unsigned mcount = pk_u16(&r);
	for (unsigned i = 0; i < mcount && !r.bad; i++)
	{
		unsigned tlen = pk_u16(&r);
		const unsigned char* target = pk_bytes(&r, tlen);
		unsigned rlen = pk_u16(&r);
		(void) pk_bytes(&r, rlen);
		unsigned long blen = pk_u32(&r);
		const unsigned char* body = pk_bytes(&r, (size_t) blen);
		if (r.bad) break;
		if (msg_fn != NULL)
		{
			if (msg_fn((const char*) target, tlen, body, (size_t) blen, user))
				return 1;
		}
	}
	return r.bad ? 0 : 1;
}

// ------------------------------------------------------------------
// Local shared objects: .sol container, storage key, harness store
// (see amf_lso.h)
// ------------------------------------------------------------------

static const unsigned char LSO_SIGNATURE[10] =
	{ 'T', 'C', 'S', 'O', 0x00, 0x04, 0x00, 0x00, 0x00, 0x00 };

static const char* lso_leaf_name(const char* name)
{
	const char* slash = strrchr(name, '/');
	return (slash != NULL) ? slash + 1 : name;
}

size_t amf_lso_file_size(const char* name, size_t body_len)
{
	// marker + length + signature + name + padding + format
	return 2 + 4 + sizeof(LSO_SIGNATURE) + 2 + strlen(lso_leaf_name(name))
	       + 3 + 1 + body_len;
}

unsigned char* amf_lso_build(const char* name, int format,
                             const unsigned char* body, size_t body_len,
                             size_t* out_len)
{
	const char* leaf = lso_leaf_name(name);
	static const unsigned char pad[3] = { 0, 0, 0 };
	AmfBuf b;
	amf_buf_init(&b);
	amf_buf_u16be(&b, 0x00BF);
	amf_buf_u32be(&b, (unsigned long) (amf_lso_file_size(name, body_len) - 6));
	amf_buf_put(&b, LSO_SIGNATURE, sizeof(LSO_SIGNATURE));
	amf_buf_short_str(&b, leaf, strlen(leaf));
	amf_buf_put(&b, pad, sizeof(pad));
	amf_buf_u8(&b, (unsigned) format);
	amf_buf_put(&b, body, body_len);
	*out_len = b.len;
	return b.data;
}

int amf_lso_parse(const unsigned char* p, size_t n, int* format,
                  const unsigned char** body, size_t* body_len)
{
	const size_t name_at = 2 + 4 + sizeof(LSO_SIGNATURE);
	if (p == NULL || n < name_at + 2) return 0;
	if (p[0] != 0x00 || p[1] != 0xBF) return 0;
	if (memcmp(p + 6, LSO_SIGNATURE, sizeof(LSO_SIGNATURE)) != 0) return 0;
	size_t name_len = ((size_t) p[name_at] << 8) | p[name_at + 1];
	size_t pos = name_at + 2 + name_len;
	if (pos + 4 > n) return 0;
	if (p[pos] != 0 || p[pos + 1] != 0 || p[pos + 2] != 0) return 0;
	int fmt = p[pos + 3];
	if (fmt != AMF_LSO_FORMAT_AMF0 && fmt != AMF_LSO_FORMAT_AMF3) return 0;
	*format = fmt;
	*body = p + pos + 4;
	*body_len = n - (pos + 4);
	return 1;
}

// Port of Ruffle core/src/shared_object.rs::local_shared_object_key. Rejects:
// invalid name characters, an empty localPath, a localPath that is not a
// '/'-bounded prefix of the SWF path, secure from a non-https movie, and any
// path segment starting with '.'.
int amf_so_full_key(const char* url, const char* name, const char* local_path,
                    int secure, int split_localhost, char* out, size_t out_cap)
{
	if (strpbrk(name, "~%&\\;:\"',<>?# ") != NULL) return 0;
	const char* sep = strstr(url, "://");
	if (sep == NULL) return 0;
	size_t scheme_len = (size_t) (sep - url);
	int is_file = scheme_len == 4 && strncmp(url, "file", 4) == 0;
	int is_https = scheme_len == 5 && strncmp(url, "https", 5) == 0;
	if (secure && !is_https) return 0;
	const char* auth = sep + 3;
	const char* path = auth + strcspn(auth, "/?#");
	char host[256];
	snprintf(host, sizeof(host), "%.*s", (int) (path - auth), auth);
	{
		// Strip userinfo and port from the authority (url::Url::host_str).
		char* at = strrchr(host, '@');
		if (at != NULL) memmove(host, at + 1, strlen(at + 1) + 1);
		char* colon = strchr(host, ':');
		if (colon != NULL) *colon = '\0';
	}
	size_t plen = strcspn(path, "?#");
	// Remove leading/trailing slashes.
	if (plen > 0 && path[0] == '/') { path++; plen--; }
	if (plen > 0 && path[plen - 1] == '/') plen--;
	if (is_file)
	{
		// Drop a Windows drive letter ("C:/..."), as Ruffle does.
		if (plen >= 3 && path[1] == ':' && path[2] == '/') { path += 3; plen -= 3; }
		snprintf(host, sizeof(host), "localhost");
	}
	else if (split_localhost && strcmp(host, "localhost") == 0)
	{
		snprintf(host, sizeof(host), "#localhost");
	}
	const char* lp = path;
	size_t lplen = plen;
	if (local_path != NULL)
	{
		lp = local_path;
		lplen = strlen(local_path);
		if (lplen == 0) return 0;
		if (lp[lplen - 1] == '/') lplen--;
		if (lplen > 0 && lp[0] == '/') { lp++; lplen--; }
		int ok = lplen <= plen && strncmp(path, lp, lplen) == 0
			&& (lplen == 0 || lplen == plen || path[lplen] == '/');
		if (!ok) return 0;
	}
	int n = snprintf(out, out_cap, "%s/%.*s/%s%s", host, (int) lplen, lp,
	                 strchr(name, '/') != NULL ? "#" : "", name);
	if (n < 0 || (size_t) n >= out_cap) return 0;
	// No path segment may start with '.' (blocks "..").
	for (const char* s = out; s != NULL; s = strchr(s, '/'))
	{
		if (*s == '/') s++;
		if (*s == '.') return 0;
	}
	return 1;
}

#ifdef __EMSCRIPTEN__
int amf_so_store_enabled(void) { return 0; }
unsigned char* amf_so_store_load(const char* key, size_t* out_len)
{
	(void) key; *out_len = 0; return NULL;
}
int amf_so_store_put(const char* key, const unsigned char* bytes, size_t len)
{
	(void) key; (void) bytes; (void) len; return 0;
}
void amf_so_store_remove(const char* key) { (void) key; }
#else
// Path of `key`'s file, or 0 (no store, or a key too long for one file name).
// verify_output.py so_store_filename() spells the same encoding.
static int so_store_path(const char* key, char* out, size_t cap)
{
	const char* dir = getenv("SWF_SO_STORE_DIR");
	if (dir == NULL || dir[0] == '\0') return 0;
	int n = snprintf(out, cap, "%s/", dir);
	if (n < 0 || (size_t) n >= cap) return 0;
	size_t pos = (size_t) n;
	size_t leaf_at = pos;
	for (const unsigned char* s = (const unsigned char*) key; *s; s++)
	{
		int plain = (*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z')
			|| (*s >= '0' && *s <= '9') || *s == '_' || *s == '-' || *s == '.';
		if (pos + 4 > cap || pos - leaf_at > 250) return 0;
		if (plain) out[pos++] = (char) *s;
		else pos += (size_t) snprintf(out + pos, cap - pos, "%%%02X", *s);
	}
	out[pos] = '\0';
	return pos > leaf_at;
}

int amf_so_store_enabled(void)
{
	const char* dir = getenv("SWF_SO_STORE_DIR");
	return dir != NULL && dir[0] != '\0';
}

unsigned char* amf_so_store_load(const char* key, size_t* out_len)
{
	*out_len = 0;
	char path[2048];
	if (!so_store_path(key, path, sizeof(path))) return NULL;
	FILE* f = fopen(path, "rb");
	if (f == NULL) return NULL;
	AmfBuf b;
	amf_buf_init(&b);
	char chunk[4096];
	size_t got;
	while ((got = fread(chunk, 1, sizeof(chunk), f)) > 0) amf_buf_put(&b, chunk, got);
	fclose(f);
	*out_len = b.len;
	return b.data;
}

int amf_so_store_put(const char* key, const unsigned char* bytes, size_t len)
{
	char path[2048];
	if (!so_store_path(key, path, sizeof(path))) return 0;
	FILE* f = fopen(path, "wb");
	if (f == NULL) return 0;
	size_t put = fwrite(bytes, 1, len, f);
	return (fclose(f) == 0) && put == len;
}

void amf_so_store_remove(const char* key)
{
	char path[2048];
	if (so_store_path(key, path, sizeof(path))) remove(path);
}
#endif
