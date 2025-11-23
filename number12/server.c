#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <systemd/sd-bus.h>

static uint32_t count = 0;

static int hello(sd_bus_message *m, void *userdata, sd_bus_error *error) {
    const char *client;
    char reply[100]; // 버퍼 크기 약간 증가
    int ret = 0;

    ret = sd_bus_message_read(m, "s", &client);
    if (ret < 0) {
        fprintf(stderr, "Failed to parse arguments\n");
        return ret;
    }
    
    sprintf(reply, "Hello %s! I have been called %d times.", client, ++count);
    printf("[Server] Method 'Hello' called by %s\n", client);
    return sd_bus_reply_method_return(m, "s", reply);
}

static int get_count(sd_bus *bus, const char *path, const char *interface,
                     const char *property, sd_bus_message *reply,
                     void *userdata, sd_bus_error *error) {
    uint32_t *pcount = (uint32_t *)userdata;
    return sd_bus_message_append(reply, "u", *pcount);
}

static const sd_bus_vtable dbusexmaple_vtable[] = {
    SD_BUS_VTABLE_START(0),
    SD_BUS_METHOD_WITH_ARGS(
        "Hello",
        SD_BUS_ARGS("s", client),
        SD_BUS_RESULT("s", reply),
        hello,
        SD_BUS_VTABLE_UNPRIVILEGED),
    SD_BUS_PROPERTY("Count", "u", get_count, 0, SD_BUS_VTABLE_PROPERTY_CONST),
    SD_BUS_SIGNAL("Tick", "u", 0),
    SD_BUS_VTABLE_END
};

int main() {
    sd_bus_slot *slot = NULL;
    sd_bus *bus = NULL;
    int ret = 0;
    uint32_t tickcount = 0;

    /* 사용자 세션 버스 연결 */
    ret = sd_bus_default_user(&bus);
    if (ret < 0) {
        fprintf(stderr, "Failed to connect to dbus-daemon\n");
        goto finish;
    }

    /* 서비스 이름 요청 */
    ret = sd_bus_request_name(bus, "org.example.MyService", 0);
    if (ret < 0) {
        fprintf(stderr, "Failed to acquire name\n");
        goto finish;
    }

    /* 객체 및 VTable 등록 */
    ret = sd_bus_add_object_vtable(bus, &slot,
        "/org/example/MyService",
        "org.example.MyService",
        dbusexmaple_vtable, &count
    );

    if (ret < 0) {
        fprintf(stderr, "Failed to add object interface\n");
        goto finish;
    }

    printf("[Server] Ready. Running loop...\n");

    time_t last = 0;
    for (;;) {
        /* 버스 요청 처리 */
        ret = sd_bus_process(bus, NULL);
        if (ret < 0) {
            fprintf(stderr, "Failed to process bus\n");
            break;
        }

        /* 처리할 작업이 없으면 대기 */
        if (ret == 0) {
            ret = sd_bus_wait(bus, (uint64_t)(1000 * 1000)); // 1s wait cap
        }

        /* 1초마다 Tick 신호 발생 */
        time_t now = time(NULL);
        if (last == 0 || now - last >= 1) {
            tickcount++;
            ret = sd_bus_emit_signal(bus,
                "/org/example/MyService",
                "org.example.MyService", "Tick", "u", tickcount);
            
            if (ret < 0) {
                fprintf(stderr, "Failed to emit signal: %s\n", strerror(-ret));
                goto finish;
            }
            
            fprintf(stderr, "[Server] Emitted Signal Tick(count=%u)\n", tickcount);
            last = now;
        }
    }

finish:
    sd_bus_slot_unref(slot);
    sd_bus_unref(bus);
    return 0;
}