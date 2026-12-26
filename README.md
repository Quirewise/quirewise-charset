# Quirewise Charset

Bounded text encoding conversion (UTF-8/16/32, Latin-1, CP125x, Shift-JIS,
GBK/GB18030, Big5, EUC, KOI8, and the rest of the generated table set).

Extracted from `quirewise-base`; depends only on
[`quirewise-types`](https://github.com/Quirewise/quirewise-types) for
`QwStatus`. The encoding tables are generated data (`src/charset_tables.h`,
~10 MB) and are the reason this is its own repository.

## API

```c
#include "quirewise/charset/charset.h"

size_t written = 0;
QwStatus status = qwcharset_convert("shift_jis", "utf-8", input, input_size,
                                    output, output_capacity, &written);
```

`QW_STATUS_ERR_RESOURCE_LIMIT` reports an output buffer that is too small;
nothing is written in that case.

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DQUIREWISE_TYPES_SOURCE_DIR=../quirewise-types
cmake --build build
ctest --test-dir build --output-on-failure
```

## Tests

`quirewise_charset_test` covers round trips and the error paths for
unsupported encodings, invalid sequences and undersized buffers.

## Licence

Apache-2.0. See [LICENSE](LICENSE).
