/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The web server that a phone's browser sends a console kit to and gets the logs from (kit.h, update.c). It serves one
 * page and three things that need the code on the console's screen, which the page asks for:
 *
 *   GET /                    the page
 *   GET /state?code=NNNN     which build is on the console, and what it says now
 *   GET /logs?code=NNNN      the last logs, as a zip
 *   POST /kit?code=NNNN      the kit's zip, as it is
 *
 * Anybody on the network can write to it, so every length is checked and nothing waits for long. A phone's browser
 * opens connections it may never use: a request is only answered once its header is whole, and until then
 * others can come.
 */
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "../runtime.h"
#include "kit.h"

#define MAX_CONNECTIONS 6
#define HEADER 4096
#define PATIENCE 20 /* seconds without a byte */
#define TICK 16     /* milliseconds */

/* clang-format off */
static const char page[] =
"<!DOCTYPE html><html lang=en><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>FF8 on the 3DS</title><style>"
"body{font:17px/1.45 system-ui,sans-serif;margin:0 auto;max-width:30em;padding:16px;background:#14161c;color:#e8e8ea}"
"h1{font-size:22px;margin:4px 0 16px}h2{font-size:18px;margin:0 0 8px}section{background:#22252e;border-radius:12px;padding:16px;margin:0 0 14px}"
"p{margin:0 0 12px}small{color:#a9adb8;font-size:14px;display:block}pre{white-space:pre-wrap;overflow-wrap:anywhere;font-size:13px;margin:0}"
"button,.b{display:block;box-sizing:border-box;width:100%;padding:14px;border:0;border-radius:10px;background:#3d6df2;color:#fff;font:inherit;"
"font-weight:600;text-align:center;text-decoration:none;margin:0 0 12px}button:disabled{opacity:.45}.q{background:#3a3f4d}"
"#code{font-size:28px;letter-spacing:.4em;text-align:center;width:100%;box-sizing:border-box;padding:10px;border-radius:10px;border:1px solid #555;"
"background:#14161c;color:#fff;margin:0 0 12px}progress{width:100%;height:14px}.bad{color:#ff9c8f}.good{color:#8fe39a}input[type=file]{position:absolute;opacity:0;width:1px}"
"input:focus-visible+.b,button:focus-visible{outline:3px solid #fff}</style>"
"<h1>FF8 on the 3DS</h1>"
"<section id=ask><form id=f><p><label for=code>The code on the console&rsquo;s lower screen</label></p>"
"<input id=code inputmode=numeric autocomplete=off maxlength=4 pattern='[0-9]{4}' required><button>Connect</button></form><p id=wrong class=bad role=alert></p></section>"
"<div id=all hidden><section><h2>Put a new kit on</h2>"
"<input type=file id=file accept='.zip,application/zip'><label for=file class='b q' id=pick>Choose ff8-console-kit.zip</label>"
"<button id=send disabled>Send it to the console</button><progress id=bar max=1 value=0 hidden></progress><p id=said role=status></p>"
"<small>Choose the .zip itself. If the phone has unpacked it into a folder, the .zip is beside that in Files or Downloads. "
"Your saves in slot 1, the settings and the discs stay as they are.</small></section>"
"<div id=rest><section><h2>Get the logs</h2><a class=b id=logs href=#>Download the last logs</a><small>One zip, with the frame times.</small></section>"
"<section><h2>On the console now</h2><pre id=build></pre></section></div></div>"
"<script>"
"var $=function(i){return document.getElementById(i)},code='';"
"function say(t,c){$('said').textContent=t;$('said').className=c||''}"
"function state(then){var x=new XMLHttpRequest();x.open('GET','/state?code='+code);x.timeout=15000;"
"x.onload=function(){then(x.status,x.responseText)};x.onerror=x.ontimeout=function(){then(0,'The console doesn\\'t answer. Is its screen still open, and the phone on the same Wi-Fi? If it says that Wi-Fi is off, press A there.')};x.send()}"
"$('f').onsubmit=function(e){e.preventDefault();code=$('code').value;$('wrong').textContent='';state(function(s,t){"
"if(s!=200){$('wrong').textContent=t;$('code').value='';return}"
"$('ask').hidden=true;$('all').hidden=false;$('build').textContent=t.slice(t.indexOf('\\n')+1);$('logs').href='/logs?code='+code})};"
"$('file').onchange=function(){var f=this.files[0];$('send').disabled=!f;$('pick').textContent=f?f.name:'Choose ff8-console-kit.zip';"
"say(f?(f.size/1048576).toFixed(1)+' MB':'')};"
"$('send').onclick=function(){var f=$('file').files[0],x=new XMLHttpRequest(),b=$('bar');if(!f)return;"
"function end(t,c){$('send').disabled=$('file').disabled=false;b.hidden=true;say(t,c)}"
"$('send').disabled=$('file').disabled=true;b.hidden=false;b.value=0;say('Sending');"
"x.open('POST','/kit?code='+code);x.setRequestHeader('Content-Type','application/zip');"
"x.upload.onprogress=function(e){if(e.total){b.value=e.loaded/e.total;say(e.loaded<e.total?'Sending: '+Math.floor(100*e.loaded/e.total)+'%':"
"'Sent. The console checks it and puts it in place.')}};"
"x.onload=function(){end(x.responseText,x.status==200?'good':'bad');if(x.status==200){$('send').disabled=$('rest').hidden=true}};"
"x.onerror=function(){state(function(s,t){end(s==200&&t.indexOf('\\n')>0?t.slice(0,t.indexOf('\\n')):'The connection was lost. The console\\'s screen says how far it came.','bad')})};"
"x.send(f)}"
"</script></html>";
/* clang-format on */

int phone_say(Phone *phone, int bad, uint32_t total, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsnprintf(phone->text, sizeof phone->text, fmt, args);
    va_end(args);
    phone->bad = bad;
    phone->total = total;
    phone->done = 0;
    return bad ? -1 : 0;
}

/* --- the connections ------------------------------------------------------------------------------ */

typedef struct {
    int fd; /* -1: free */
    time_t since;
    uint32_t number; /* the lowest came first */
    size_t size;
    char header[HEADER + 1];
} Connection;

/* Returns 1 when the socket is ready, 0 when it isn't within PATIENCE seconds, and -1 when tick says to stop. */
static int wait_for(Phone *phone, int fd, short events) {
    const time_t start = time(NULL);
    while (1) {
        struct pollfd p = {fd, events, 0};
        if (phone->tick(phone)) {
            return -1;
        }
        if (poll(&p, 1, TICK) > 0) {
            return 1;
        }
        if (time(NULL) - start > PATIENCE) {
            return 0;
        }
    }
}

static int again(void) {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}

static int send_whole(Phone *phone, int fd, const void *data, size_t size) {
    const char *at = data;
    while (size) {
        ssize_t n = send(fd, at, size < 0x4000 ? size : 0x4000, MSG_NOSIGNAL);
        if (n > 0) {
            at += n;
            size -= (size_t)n;
        } else if (n == 0 || !again() || wait_for(phone, fd, POLLOUT) != 1) {
            return -1;
        }
    }
    return 0;
}

/* Let the phone read the answer: a connection closed with bytes unread is reset, and the browser then drops the answer. */
static void hang_up(Phone *phone, int fd) {
    char rest[1024];
    const time_t start = time(NULL);
    shutdown(fd, SHUT_WR);
    while (time(NULL) - start < 3) {
        struct pollfd p = {fd, POLLIN, 0};
        if (poll(&p, 1, TICK) > 0) {
            ssize_t n = recv(fd, rest, sizeof rest, 0);
            if (n == 0 || (n < 0 && !again())) {
                break;
            }
        } else if (phone->tick(phone)) {
            break;
        }
    }
}

static int send_header(Phone *phone, int fd, const char *status, const char *type, uint32_t size) {
    char header[320];
    int n = snprintf(header, sizeof header,
                     "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %u\r\nCache-Control: no-store\r\nConnection: close\r\n%s\r\n",
                     status, type, (unsigned int)size,
                     type[0] == 'a' ? "Content-Disposition: attachment; filename=\"ff8-logs.zip\"\r\n" : "");
    return send_whole(phone, fd, header, (size_t)n);
}

static void answer(Phone *phone, int fd, const char *status, const char *text) {
    const size_t n = strlen(text);
    if (send_header(phone, fd, status, "text/plain; charset=utf-8", (uint32_t)n) == 0) {
        send_whole(phone, fd, text, n);
    }
}

/* --- what it is asked ----------------------------------------------------------------------------- */

/* Whether the request has the code. When not, it has been answered. */
static int code_given(Phone *phone, int fd, const char *query) {
    const char *given = query && strncmp(query, "code=", 5) == 0 ? query + 5 : "";
    char text[120];
    if (phone->tries > 0 && strcmp(given, phone->code) == 0) {
        return 1;
    }
    if (given[0] && phone->tries > 0) {
        phone->tries--;
    }
    if (phone->tries > 0) {
        snprintf(text, sizeof text, "That isn't the code on the console. %d more %s.", phone->tries, phone->tries == 1 ? "try" : "tries");
    } else {
        snprintf(text, sizeof text, "Too many wrong codes. On the console, press B and open this again for a new one.");
        phone_say(phone, 1, 0, "Too many wrong codes. B, then open this again for a new one.");
    }
    answer(phone, fd, "403 Forbidden", text);
    return 0;
}

/* The value of a header's line, or NULL. *count says how often it is there. */
static const char *find_line(const char *header, const char *name, int *count) {
    const char *at = header, *found = NULL;
    const size_t n = strlen(name);
    *count = 0;
    while ((at = strstr(at, "\r\n")) != NULL) {
        at += 2;
        if (strncasecmp(at, name, n) == 0) {
            found = at + n;
            (*count)++;
        }
    }
    return found;
}

/* The size of what comes after the header, or 0 when it doesn't say or makes no sense. */
static uint32_t body_size(const char *header) {
    uint32_t size = 0;
    int count, digits = 0;
    const char *at = find_line(header, "Transfer-Encoding:", &count);
    if (at) {
        return 0;
    }
    at = find_line(header, "Content-Length:", &count);
    if (count != 1) {
        return 0;
    }
    while (*at == ' ') {
        at++;
    }
    for (; *at >= '0' && *at <= '9' && digits < 10; at++, digits++) {
        size = size > KIT_MAX ? size : size * 10 + (uint32_t)(*at - '0');
    }
    return *at == '\r' ? size : 0;
}

static void send_state(Phone *phone, int fd) {
    char text[1400];
    size_t n = (size_t)snprintf(text, sizeof text, "%s\n", phone->text);
    FILE *f = fopen("build.txt", "r");
    if (f) {
        n += fread(text + n, 1, sizeof text - 1 - n, f);
        fclose(f);
    } else {
        n += (size_t)snprintf(text + n, sizeof text - n, "a build without build.txt\n");
    }
    text[n] = 0;
    answer(phone, fd, "200 OK", text);
}

static void send_logs(Phone *phone, int fd) {
    uint32_t size;
    char *buffer = malloc(KIT_CHUNK);
    KitLogs *logs = buffer ? kit_logs_open(&size) : NULL;
    int n = -1;
    if (!logs) {
        answer(phone, fd, "404 Not Found", "There are no logs on the console yet.");
        free(buffer);
        return;
    }
    phone_say(phone, 0, size, "Sending the logs");
    if (send_header(phone, fd, "200 OK", "application/zip", size) == 0) {
        while ((n = kit_logs_read(logs, buffer)) > 0 && send_whole(phone, fd, buffer, (size_t)n) == 0) {
            phone->done += (uint32_t)n;
        }
    }
    kit_logs_close(logs);
    free(buffer);
    if (n == 0) {
        phone->sent = 1;
        phone_say(phone, 0, 0, "The logs are on the phone.");
    } else {
        phone_say(phone, 1, 0, "The logs didn't get to the phone. Try again.");
    }
}

/* Write what comes to the card. Returns 0, or -1 with the phone's text saying why not. */
static int receive(Phone *phone, Connection *c, size_t header, uint32_t size) {
    static const char *const lost = "The connection was lost before the kit was here. Nothing was changed. Send it again.";
    uint8_t *buffer;
    uint32_t left = size;
    size_t n = c->size - header;
    int bad = 0;
    FILE *f;
    if (kit_room(phone, size) != 0) {
        return -1;
    }
    kit_begin();
    f = fopen(KIT_ZIP, "wb");
    buffer = malloc(KIT_CHUNK);
    if (!f || !buffer) {
        bad = 1;
    } else {
        phone_say(phone, 0, size, "Receiving the kit");
        n = n < left ? n : left;
        memcpy(buffer, c->header + header, n);
    }
    while (!bad) {
        ssize_t got;
        if (n == KIT_CHUNK || n == left) {
            if (fwrite(buffer, 1, n, f) != n) {
                bad = 1;
                break;
            }
            left -= (uint32_t)n;
            n = 0;
            if (left == 0) {
                break;
            }
        }
        got = recv(c->fd, buffer + n, left - n < KIT_CHUNK - n ? left - n : KIT_CHUNK - n, 0);
        if (got > 0) {
            n += (size_t)got;
            phone->done += (uint32_t)got;
            if (phone->tick(phone)) {
                bad = 2;
            }
        } else if (got == 0 || !again()) {
            bad = 3;
        } else {
            int ready = wait_for(phone, c->fd, POLLIN);
            bad = ready == 1 ? 0 : ready == 0 ? 3 : 2;
        }
    }
    free(buffer);
    if (f && fclose(f) != 0 && !bad) {
        bad = 1;
    }
    if (bad) {
        kit_clean();
    }
    return bad == 0 ? 0
                    : phone_say(phone, 1, 0, "%s", bad == 1   ? "The kit can't be written to the card. Is it full? Nothing was changed."
                                                   : bad == 2 ? "Stopped. Nothing was changed."
                                                              : lost);
}

static void take_kit(Phone *phone, Connection *c, size_t header) {
    const uint32_t size = body_size(c->header);
    if (size == 0) {
        phone_say(phone, 1, 0, "The browser didn't say how large the file is.");
        answer(phone, c->fd, "411 Length Required", phone->text);
        return;
    }
    if (size > KIT_MAX) {
        phone_say(phone, 1, 0, "That file is far too large for a console kit.");
        answer(phone, c->fd, "413 Content Too Large", phone->text);
        return;
    }
    if (receive(phone, c, header, size) != 0 || kit_install(phone) != 0) {
        answer(phone, c->fd, "422 Unprocessable Content", phone->text);
        return;
    }
    phone_say(phone, 0, 0, "%s", phone->restarts ? "The new build is in place. The console starts it now."
                                                 : "The new build is in place. Close ff8 on the console and start it again.");
    answer(phone, c->fd, "200 OK", phone->text);
    phone->sent = phone->installed = 1;
}

/* The header is whole, and ends in 0 where the empty line was. Returns 1 for the page and what the code opens. */
static int handle(Phone *phone, Connection *c, size_t header) {
    char target[64], *query;
    const char *end;
    const int post = strncmp(c->header, "POST ", 5) == 0;
    const char *start = c->header + (post ? 5 : 4);
    if (!post && strncmp(c->header, "GET ", 4) != 0) {
        answer(phone, c->fd, "405 Method Not Allowed", "Only GET and POST.");
        return 0;
    }
    end = strpbrk(start, " \r");
    if (!end || strncmp(end, " HTTP/1.", 8) != 0 || (size_t)(end - start) >= sizeof target) {
        answer(phone, c->fd, "400 Bad Request", "That request makes no sense.");
        return 0;
    }
    memcpy(target, start, (size_t)(end - start));
    target[end - start] = 0;
    query = strchr(target, '?');
    if (query) {
        *query++ = 0;
    }
    if (!post && strcmp(target, "/") == 0) {
        if (send_header(phone, c->fd, "200 OK", "text/html; charset=utf-8", sizeof page - 1) == 0) {
            send_whole(phone, c->fd, page, sizeof page - 1);
        }
        return 1;
    } else if (post ? strcmp(target, "/kit") != 0 : strcmp(target, "/state") != 0 && strcmp(target, "/logs") != 0) {
        answer(phone, c->fd, "404 Not Found", "There is nothing here.");
    } else if (code_given(phone, c->fd, query)) {
        if (post) {
            take_kit(phone, c, header);
        } else if (target[1] == 's') {
            send_state(phone, c->fd);
        } else {
            send_logs(phone, c->fd);
        }
        return 1;
    }
    return 0;
}

static void drop(Connection *c) {
    close(c->fd);
    c->fd = -1;
}

static void accept_one(Connection *connections, int listener) {
    static uint32_t number;
    Connection *c = &connections[0];
    int i, fd = accept(listener, NULL, NULL);
    if (fd < 0) {
        return;
    }
    /* The place that is free, or else the one that has been waiting longest. */
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i].fd < 0) {
            c = &connections[i];
            break;
        }
        if (connections[i].number < c->number) {
            c = &connections[i];
        }
    }
    if (c->fd >= 0) {
        drop(c);
    }
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
    c->fd = fd;
    c->since = time(NULL);
    c->number = number++;
    c->size = 0;
}

/* Returns whether a phone was served: it had the page, or the code. */
static int read_more(Phone *phone, Connection *c) {
    int served = 0;
    char *end;
    ssize_t got = recv(c->fd, c->header + c->size, HEADER - c->size, 0);
    if (got <= 0) {
        if (got == 0 || !again()) {
            drop(c);
        }
        return 0;
    }
    c->size += (size_t)got;
    c->header[c->size] = 0;
    end = strstr(c->header, "\r\n\r\n");
    if (end) {
        end[2] = 0;
        served = handle(phone, c, (size_t)(end + 4 - c->header));
    } else if (c->size < HEADER) {
        return 0;
    } else {
        answer(phone, c->fd, "431 Request Header Fields Too Large", "That request is too long.");
    }
    hang_up(phone, c->fd);
    drop(c);
    return served;
}

static int too_quiet(const Phone *phone, time_t heard) {
    const int patience = phone->sent && phone->patience > PHONE_AFTERWARDS ? PHONE_AFTERWARDS : phone->patience;
    return patience && time(NULL) - heard >= patience;
}

void phone_serve(Phone *phone, int listener) {
    Connection *connections = calloc(MAX_CONNECTIONS, sizeof *connections);
    time_t heard = time(NULL);
    int i;
    phone->sent = phone->idle = 0;
    if (!connections) {
        phone_say(phone, 1, 0, "There isn't enough memory.");
        return;
    }
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i].fd = -1;
    }
    while (!phone->installed && !phone->tick(phone)) {
        struct pollfd p[MAX_CONNECTIONS + 1] = {{listener, POLLIN, 0}};
        Connection *of[MAX_CONNECTIONS + 1];
        int n = 1;
        if (too_quiet(phone, heard)) {
            phone->idle = 1;
            break;
        }
        for (i = 0; i < MAX_CONNECTIONS; i++) {
            if (connections[i].fd >= 0 && time(NULL) - connections[i].since > PATIENCE) {
                drop(&connections[i]);
            }
            if (connections[i].fd >= 0) {
                p[n].fd = connections[i].fd;
                p[n].events = POLLIN;
                of[n++] = &connections[i];
            }
        }
        if (poll(p, (nfds_t)n, TICK) <= 0) {
            continue;
        }
        for (i = 1; i < n && !phone->installed; i++) {
            if (p[i].revents) {
                if (read_more(phone, of[i])) {
                    heard = time(NULL);
                }
            }
        }
        if (p[0].revents) {
            accept_one(connections, listener);
        }
    }
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i].fd >= 0) {
            drop(&connections[i]);
        }
    }
    free(connections);
}
