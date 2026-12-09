#!/bin/bash
PKG_CODE="SSTpmidi"
VERSION="2.4.0"
# Source fix: errno.h + sizeof incomplete type (2026-04-09)
SOURCE_COMMIT="38f3af7bf606a8b792b77727f532a4956395c8d4"
URL="https://github.com/Sunstorm-Project/playmidi/archive/${SOURCE_COMMIT}.tar.gz"
SHA256="d8219290ebecab3ceedad72aa9129b025ca4e31d791a477f7ef3023a334fd5ea"

build_playmidi() {
    banner "Building: playmidi ${VERSION}"
    local dest="${STAGING}/playmidi"
    rm -rf "$dest"

    ensure_deps playmidi

    download "${URL}" "${SOURCES}/playmidi-${SOURCE_COMMIT}.tar.gz"
    verify_sha256 "${SOURCES}/playmidi-${SOURCE_COMMIT}.tar.gz" "${SHA256}"
    cd "$WORK" && rm -rf "playmidi-${SOURCE_COMMIT}" && tar xf "${SOURCES}/playmidi-${SOURCE_COMMIT}.tar.gz"
    cd "${WORK}/playmidi-${SOURCE_COMMIT}"

    patch -p1 < "${PACKAGES_DIR}/playmidi/midi-input.patch" || return 1

    # UPSTREAM BUG (playmidi): playmidi.c uses errno/EAGAIN without
    # including <errno.h>. Remove when upstream adds the include.
    if ! grep -q '^#include <errno.h>' playmidi.c; then
        # Anchor on the first #include line in the file — works
        # regardless of which standard header upstream lists first.
        local first_include_lineno
        first_include_lineno=$(grep -n '^#include' playmidi.c | head -1 | cut -d: -f1)
        if [ -z "${first_include_lineno}" ]; then
            log "  playmidi errno.h patch FAILED — no #include lines found in playmidi.c"
            return 1
        fi
        sed -i "${first_include_lineno}a #include <errno.h>" playmidi.c
        grep -q '^#include <errno.h>' playmidi.c || { log "  playmidi errno.h patch did not take"; return 1; }
    fi

    # UPSTREAM BUG (playmidi): solaris_midi.h ends with a flexible array
    # member `unsigned char data[]` that downstream code sizeof()s.
    # C99 flexible arrays can't be sized at compile time. Replace with
    # `data[1]` (C89 trailing-array idiom) so sizeof returns 1.
    # Remove when upstream switches to a sized / pointer-based layout.
    # solaris_midi.h has flexible-array members like
    # `unsigned char _seqbuf[]` and `unsigned char data[]`. Code does
    # sizeof() on them via SEQ_MIDIOUT macro, which is illegal on C99
    # flexible arrays. Convert any `unsigned char <name>[]` to `[1]`
    # so sizeof returns 1 (legacy C89 trailing-array idiom).
    if [ -f solaris_midi.h ]; then
        sed -i -E 's/unsigned char[[:space:]]+([A-Za-z_][A-Za-z0-9_]*)\[\]/unsigned char \1[1]/g' \
            solaris_midi.h
    fi

    # ncurses installs headers into ${PREFIX}/include/ncurses/ (subdir,
    # not directly at ${PREFIX}/include/ncurses.h).  io_ncurses.c does
    # `#include <ncurses.h>`, so we need the subdir on -I.
    local ncurses_cppflags="-I${SYSROOT}${PREFIX}/include/ncurses"

    # UPSTREAM TYPO: io_ncurses.c references gsvoice[s] (2 occurrences)
    # when the actual header/array is gmvoice[s] (5 occurrences in the
    # same file).  Global gs→gm replacement on this token.
    if grep -q 'gsvoice' io_ncurses.c; then
        sed -i 's/\bgsvoice/gmvoice/g' io_ncurses.c
    fi

    # Upstream declares mt32pgm[] and n_freq[] extern in emumidi.h but
    # ships no source defining them (historical mt32pgm.h/nrfreq.h were
    # dropped).  Drop in local stubs from the package dir.
    cp "${PACKAGES_DIR}/playmidi/mt32_tables.c" ./mt32_tables.c

    log "  Compiling playmidi..."
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o mt32_tables.o mt32_tables.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o readmidi.o readmidi.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o playmidi.o playmidi.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o playevents.o playevents.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o emumidi.o emumidi.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o patchload.o patchload.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} ${ncurses_cppflags} \
        -c -o io_ncurses.o io_ncurses.c
    ${CC} ${COMMON_CFLAGS} ${COMMON_CPPFLAGS} -c -o playmidi_solaris.o playmidi_solaris.c

    log "  Linking playmidi..."
    ${CC} ${COMMON_LDFLAGS} \
        -o playmidi \
        playmidi.o readmidi.o playevents.o emumidi.o patchload.o \
        io_ncurses.o playmidi_solaris.o mt32_tables.o \
        ${COMMON_LIBS} -lncurses -lsocket -lnsl -lz

    log "  Installing playmidi..."
    mkdir -p "${dest}${PREFIX}/bin" "${dest}${PREFIX}/share/man/man1"
    cp playmidi "${dest}${PREFIX}/bin/"
    [ -f playmidi.1 ] && cp playmidi.1 "${dest}${PREFIX}/share/man/man1/"

    pkg_staging "${PKG_CODE}" "${VERSION}" "${dest}" "${PACKAGES_DIR}/playmidi"
}
