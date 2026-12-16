/* Use the SDK's shared RFC 1951 codec in both C and portable ZX images. */
/* Keep the codec implementation private to the raylib header. */
#define read32 zr_zip_read32
#define write32 zr_zip_write32
#define adler zr_zip_adler
#define Writer zr_zip_Writer
#define send_bits zr_zip_send_bits
#define reverse zr_zip_reverse
#define fixed_code zr_zip_fixed_code
#define match_code zr_zip_match_code
#define extension zr_zip_extension
#define sequence zr_zip_sequence
#define extend zr_zip_extend
#define un_lz4 zr_zip_un_lz4
#define Output zr_zip_Output
#define append zr_zip_append
#define Inflate zr_zip_Inflate
#define Huffman zr_zip_Huffman
#define bits zr_zip_bits
#define tree zr_zip_tree
#define symbol zr_zip_symbol
#define output zr_zip_output
#define codes zr_zip_codes
#define dynamic zr_zip_dynamic
#define ZIRAN_ZIP_API static inline
#include "../zip/codecs.c"
#include "../zip/deflate.c"
#undef ZIRAN_ZIP_API
#undef read32
#undef write32
#undef adler
#undef Writer
#undef send_bits
#undef reverse
#undef fixed_code
#undef match_code
#undef extension
#undef sequence
#undef extend
#undef un_lz4
#undef Output
#undef append
#undef Inflate
#undef Huffman
#undef bits
#undef tree
#undef symbol
#undef output
#undef codes
#undef dynamic

static inline unsigned int ComputeCRC32(const unsigned char *data, int dataSize) {
  return data && dataSize > 0 ? ziran_zip_crc32(0, data, (size_t)dataSize) : 0;
}

static inline unsigned char *CompressData(const unsigned char *data, int length,
                                          int *size) {
  if (!size) {
    return NULL;
  }
  *size = 0;
  if (!data || length < 0) {
    return NULL;
  }
  size_t written = 0;
  unsigned char *bytes = zc_compress(ZC_DEFLATE, data, length, 8, &written);
  if (written > 2147483647) {
    free(bytes);
    return NULL;
  }
  if (bytes) {
    *size = written;
  }
  return bytes;
}

static inline unsigned char *DecompressData(const unsigned char *data, int length,
                                            int *size) {
  if (!size) {
    return NULL;
  }
  *size = 0;
  if (!data || length < 1) {
    return NULL;
  }
  size_t written = 0;
  unsigned char *bytes =
      zc_decompress(ZC_DEFLATE, data, length, 64u * 1024u * 1024u, &written);
  if (bytes) {
    *size = written;
  }
  return bytes;
}
