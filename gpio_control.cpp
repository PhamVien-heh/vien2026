#include <iostream>
#include <pigpiod_if2.h>
#include "gpio_config.h"
#include "gpio_control.h"

// -------------------- Connect / Disconnect --------------------
bool pigpioConnect(int &pi)
{
    // pigpio_start() trả về handle pi để gọi các hàm GPIO :contentReference[oaicite:9]{index=9}
    pi = pigpio_start(nullptr, nullptr);
    if (pi < 0)
    {
        std::cout << "❌ Khong ket noi duoc pigpio daemon.\n"
                     "   Hay chay: sudo pigpiod\n";
        return false;
    }
    return true;
}

void pigpioDisconnect(int pi)
{
    pigpio_stop(pi); // :contentReference[oaicite:10]{index=10}
}

// -------------------- Setup pins --------------------
void setupPins(int pi)
{
    set_mode(pi, LED_PIN, PI_OUTPUT);
    gpio_write(pi, LED_PIN, 0);

    set_mode(pi, BUTTON_PIN, PI_INPUT);

    // Lưu ý: Nếu bạn dùng điện trở kéo lên/kéo xuống ngoài,
    // thì logic read sẽ khác nhau. Phần polling bên dưới đang bám kiểu
    // "nhấn -> LOW" giống cách kiểm tra trong ví dụ hello_button. :contentReference[oaicite:11]{index=11}
}

// -------------------- Mode 1: Blink --------------------
void blinkOnce(int pi, double onSec, double offSec)
{
    gpio_write(pi, LED_PIN, 1);
    time_sleep(onSec);
    gpio_write(pi, LED_PIN, 0);
    time_sleep(offSec);
}

// -------------------- Mode 2: Button polling --------------------
void runButtonHoldToLight(int pi)
{
    std::cout << "\n[MODE 2] Button hold-to-light\n"
                 "- Nhan giu nut: LED sang\n"
                 "- Tha nut: LED tat\n"
                 "- Ctrl+C de thoat\n\n";

    while (true)
    {
        // Theo ví dụ: nếu read == false (LOW) thì bật LED :contentReference[oaicite:12]{index=12}
        if (gpio_read(pi, BUTTON_PIN) == 0)
            gpio_write(pi, LED_PIN, 1);
        else
            gpio_write(pi, LED_PIN, 0);

        time_sleep(0.01); // giảm CPU
    }
}

// -------------------- Mode 3: Callback counter --------------------
// Signature callback theo sách: void func(int pi, unsigned gpio, unsigned edge, unsigned foo) :contentReference[oaicite:13]{index=13}
static void button_event(int /*pi*/, unsigned /*gpio*/, unsigned /*edge*/, unsigned /*foo*/)
{
    static int count = 0;
    std::cout << "Button event. Count = " << ++count << "\n";
}

void runButtonCallbackCounter(int pi, int runtimeSec)
{
    std::cout << "\n[MODE 3] Callback counter\n"
                 "- Dem so lan bam trong " << runtimeSec << " giay\n"
                 "- Ket thuc tu dong\n\n";

    // edge: RISING_EDGE / FALLING_EDGE / EITHER_EDGE :contentReference[oaicite:14]{index=14}
    int cb_id = callback(pi, BUTTON_PIN, EITHER_EDGE, button_event);
    if (cb_id < 0)
    {
        std::cout << "Tao callback that bai";
        return;
    }

    time_sleep(runtimeSec);

    // cancel callback :contentReference[oaicite:15]{index=15}
    callback_cancel(cb_id);
    std::cout << " Da dung callback";
}
