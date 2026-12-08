#ifndef QUIREWISE_CHARSET_H
#define QUIREWISE_CHARSET_H

#include "quirewise/types/status.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*! Return the ABI version compiled into the installed charset package. */
uint32_t qwcharset_abi_version(void);

/* Convert a byte sequence between supported encodings without a terminator.
 * Names are ASCII case-insensitive; hyphens, underscores, spaces, and dots
 * are ignored. Supported encodings include UTF-8, UTF-16LE/BE, UTF-32LE/BE,
 * ASCII, Latin-1, Windows-1250 through Windows-1258, ISO-8859-7, KOI8-R/U,
 * DOS code pages 437/850/852/866/874, Mac Roman, GBK, GB2312, GB18030, Big5,
 * CP950, CP932/Shift-JIS, CP949, EUC-JP, and EUC-KR. EUC-TW is not supported.
 *
 * Set output to NULL and output_capacity to zero to query the required output
 * size. Otherwise output_size receives the required or produced byte count.
 * On QW_STATUS_ERR_RESOURCE_LIMIT no output bytes are written. Input and
 * output buffers must not overlap. The result is not null-terminated. */
QwStatus qwcharset_convert(const char *source_encoding,
                                   const char *destination_encoding,
                                   const void *input, size_t input_size,
                                   void *output, size_t output_capacity,
                                   size_t *output_size);

#ifdef __cplusplus
}
#endif

#endif
