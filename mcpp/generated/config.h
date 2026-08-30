/* meson's config.h for libxkbcommon, written out for Linux with a
   GCC-compatible toolchain.
   ─────────────────────────────────────────────────────────────────────────
   THE PATH MACROS ARE EMPTY ON PURPOSE.

   libxkbcommon compiles keymaps; it contains none. Upstream bakes the
   xkeyboard-config prefix in here, which after relocation means the HOST's
   dataset — the same shape as libgbm's backend path and libglvnd's vendor
   directory, and it gets the same answer.

   `xkb_context_getenv(ctx, "XKB_CONFIG_ROOT")` is consulted FIRST
   (src/context.c:236) and these are only the fallback, so an empty value makes
   a missing dataset say "no keymap found" rather than silently using the
   host's. `compat.xkeyboard-config` supplies the data; the environment names
   the path. */
#ifndef MCPP_XKBCOMMON_CONFIG_H
#define MCPP_XKBCOMMON_CONFIG_H

#define DFLT_XKB_CONFIG_ROOT ""
#define DFLT_XKB_CONFIG_EXTRA_PATH ""
#define DFLT_XKB_LEGACY_ROOT ""
#define XLOCALEDIR ""

#define DEFAULT_XKB_RULES "evdev"
#define DEFAULT_XKB_MODEL "pc105"
#define DEFAULT_XKB_LAYOUT "us"
#define DEFAULT_XKB_VARIANT NULL
#define DEFAULT_XKB_OPTIONS NULL

#define LIBXKBCOMMON_VERSION "1.13.2"

#define HAVE_UNISTD_H 1
#define HAVE_DIRENT_H 1
#define HAVE_STRNDUP 1
#define HAVE_MMAP 1
#define HAVE_MKOSTEMP 1
#define HAVE_POSIX_FALLOCATE 1
#define HAVE_OPEN_MEMSTREAM 1
#define HAVE_SECURE_GETENV 1
#define HAVE_ASPRINTF 1
#define HAVE_VASPRINTF 1
#define HAVE_NEWLOCALE 1
#define HAVE_REAL_PATH 1
#define HAVE___BUILTIN_EXPECT 1

/* HAVE_EACCESS / HAVE_EUIDACCESS are deliberately NOT defined, and that is a
   decision rather than an omission.

   src/utils.h:266 calls eaccess() under this macro -- but utils.h does not
   include <unistd.h>, so whether the declaration is in scope depends on what
   the INCLUDING .c happened to pull in first. Upstream's meson probes with a
   prefix that includes <unistd.h>, so the probe answers yes and the header
   then uses it in files where it is not declared. Measured: five translation
   units fail with "implicit declaration of function 'eaccess'".

   Undefined, check_eaccess() returns true -- upstream's own fallback for
   platforms with neither. The difference is that an unreadable keymap file is
   discovered by the open() that follows rather than skipped a moment earlier.

   HAVE_ICU and the HAVE_XKBCLI_* switches are absent because this package
   builds the LIBRARY only: the xkbcli tools need ICU and a Wayland/X11 client
   stack, and nothing in this index asks for them. */

#endif
