#include <stdint.h>
#include <vfs.h>
#include <tty.h>
#include <devfs.h>
#include <kprint.h>

void log_run(void) {
    tty_t *t1 = create_tty("/dev/tty1");

    if (!t1) {
        log_error("Creation of TTY1 failed!\n");
        return;
    }

    const char *welcome = "KittyyOS LOGS:\n";

    tty_write_buffer(t1, welcome, strlen(welcome));

    log_tty_ready(t1);
}