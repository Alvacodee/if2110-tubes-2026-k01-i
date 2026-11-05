# Driver ADT

Program pengujian untuk tiap ADT. Satu ADT satu driver, namanya `<adt>_driver.c`, dan punya `main` sendiri. Uji juga kasus gagalnya, bukan cuma kasus normal.

## Cara menjalankan

```sh
make run-driver DRIVER=drivers/`<adt>_driver.c`

contoh: 
make run-driver DRIVER=drivers/tree_driver.c
```

Kalau hanya mau kompilasi:

```sh
make driver DRIVER=drivers/`<adt>_driver.c`
./bin/drivers/`<adt>_driver`

contoh:
make driver DRIVER=drivers/tree_driver.c
./bin/drivers/tree_driver
```

## Catatan

- Include header dari `header/`, misalnya `#include "adt/tree.h"`.
- Driver ikut di-link dengan semua `.c` di `src/` kecuali `main.c`, jadi kalau ada modul lain yang error, driver juga gagal dibangun.
