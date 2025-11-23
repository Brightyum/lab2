#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus.h>

static int on_tick(sd_bus_message *m, void *userdata, sd_bus_error *ret_error)
{
    uint32_t count = 0;
    int ret = sd_bus_message_read(m, "u", &count);
    if (ret < 0) return ret;
    printf("[Client] Received Signal: Tick(count=%u)\n", count);
    return 0;
}

int main() {
    sd_bus_error error = SD_BUS_ERROR_NULL;
    sd_bus_message *m = NULL;
    sd_bus *bus = NULL;
    sd_bus_slot *sigslot = NULL;
    const char *reply;
    int ret;

    /* 1. 버스 연결 (기존 코드에 누락된 부분 추가) */
    ret = sd_bus_default_user(&bus);
    if (ret < 0) {
        fprintf(stderr, "Failed to connect to dbus-daemon\n");
        goto finish;
    }

    /* 2. Hello 메서드 호출 */
    ret = sd_bus_call_method(bus,
        "org.example.MyService",      /* 서비스 이름 */
        "/org/example/MyService",     /* 객체 경로 */
        "org.example.MyService",      /* 인터페이스 */
        "Hello",                      /* 메서드 이름 */
        &error,                       /* 에러 객체 */
        &m,                           /* 응답 메시지 저장 */
        "s",                          /* 인자 타입 */
        "ClientUser");                /* 인자 값 */

    if (ret < 0) {
        fprintf(stderr, "Failed to issue method call: %s\n", error.message);
        goto finish;
    }

    /* 응답 메시지 파싱 */
    ret = sd_bus_message_read(m, "s", &reply);
    if (ret < 0) {
        fprintf(stderr, "Failed to parse response message\n");
        goto finish;
    }
    printf("[Client] Method Return: %s\n", reply);
    
    /* 3. Count 속성 가져오기 */
    uint32_t prop_count = 0;
    ret = sd_bus_get_property_trivial(bus,
        "org.example.MyService",
        "/org/example/MyService",
        "org.example.MyService",
        "Count",
        &error,
        'u',
        &prop_count);
        
    if (ret < 0) {
        fprintf(stderr, "Failed to get property: %s\n", error.message);
        goto finish;
    }
    printf("[Client] Property Count = %u\n", prop_count);

    /* 4. Tick 신호 수신 대기 등록 */
    ret = sd_bus_add_match(bus, &sigslot,
        "type='signal',interface='org.example.MyService',member='Tick',path='/org/example/MyService'",
        on_tick, NULL);

    if (ret < 0) {
        fprintf(stderr, "Failed to add match: %s\n", strerror(-ret));
        goto finish;
    }

    printf("[Client] Listening for Tick signals for ~10 seconds...\n");

    /* 이벤트 루프: 약 10초간 신호 대기 */
    for (int i = 0; i < 100; i++) {
        ret = sd_bus_process(bus, NULL);
        if (ret < 0) {
            fprintf(stderr, "sd_bus_process: %s\n", strerror(-ret));
            goto finish;
        }
        if (ret == 0) {
            /* 처리할 메시지가 없으면 100ms 대기 */
            ret = sd_bus_wait(bus, (uint64_t)(100 * 1000));
        }
    }

finish:
    sd_bus_error_free(&error);
    sd_bus_message_unref(m);
    sd_bus_unref(bus);
    return 0;
}