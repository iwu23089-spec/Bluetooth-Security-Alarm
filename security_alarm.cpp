#include <iostream>
#include <string>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "microblue.h"
#include "LED.h"
#include "button.h"

using namespace std;

#define COMMANDER_DEVICE_NAME "CET2411_Ivan"

enum SecurityState
{
    DISARMED,
    COUNTDOWN,
    ARMED,
    ALARM
};

// Security alarm controller class
class SecurityAlarm
{
private:

    LED red;
    LED yellow;
    DIMMABLE_LED green;
    BUTTON door;

    SecurityState state = DISARMED;

    uint32_t startTime = 0;
    uint32_t countdown = 3000;
    uint32_t lastPrint = 0;

public:

    // Constructor
    SecurityAlarm()
        : red(5), yellow(10), green(15), door(16)
    {
        adc_init();
        adc_gpio_init(26);
        adc_select_input(0);

        cout << "Bluetooth Security Alarm System" << endl;
        cout << "System DISARMED" << endl;
    }

    // Arm the security system
    void arm()
    {
        if (state == DISARMED)
        {
            uint16_t reading = adc_read();

            countdown = 3000 +
                (reading * 7000u / 4095u);

            startTime = to_ms_since_boot(
                get_absolute_time());

            state = COUNTDOWN;

            cout << "Arming in "
                 << countdown / 1000.0
                 << " seconds" << endl;
        }
    }

    // Disarm the security system
    void disarm()
    {
        state = DISARMED;

        cout << "System DISARMED" << endl;
    }

    // Reset the security system
    void reset()
    {
        state = DISARMED;
        startTime = 0;

        cout << "System RESET" << endl;
    }

    // Update the security system
    void update()
    {
        door.update();

        uint32_t now = to_ms_since_boot(
            get_absolute_time());

        bool doorPressed = door.justPressed();

        if (doorPressed)
        {
            cout << "Door button pressed!" << endl;
        }

        // Display input readings every second
        if (now - lastPrint >= 1000)
        {
            lastPrint = now;

            cout << "ADC: " << adc_read()
                 << " | Button: " << gpio_get(16)
                 << endl;
        }

        // Manage the four operating states
        switch (state)
        {
            case DISARMED:

                green.setBrightness(100);
                yellow.setState(false);
                red.setState(false);

                break;

            case COUNTDOWN:

                green.setBrightness(0);
                red.setState(false);

                yellow.setState(
                    ((now - startTime) / 250) % 2 == 0);

                if (now - startTime >= countdown)
                {
                    state = ARMED;

                    cout << "System ARMED" << endl;
                }

                break;

            case ARMED:

                green.setBrightness(0);
                yellow.setState(true);
                red.setState(false);

                if (doorPressed || gpio_get(16) == 0)
                {
                    state = ALARM;
                    startTime = now;

                    cout << "ALARM TRIGGERED!" << endl;
                    cout << "Door opened!" << endl;
                }

                break;

            case ALARM:

                green.setBrightness(0);
                yellow.setState(false);

                red.setState(
                    ((now - startTime) / 200) % 2 == 0);

                break;
        }
    }
};

// Main program
int main()
{
    stdio_init_all();
    sleep_ms(2000);

    MicroBlueManager phone;

    if (!phone.begin(COMMANDER_DEVICE_NAME))
    {
        cout << "Bluetooth initialization failed" << endl;
        return 1;
    }

    SecurityAlarm alarm;

    while (true)
    {
        phone.update();

        // Receive Bluetooth commands
        if (phone.available())
        {
            MicroBlueMessage msg = phone.read();

            cout << msg.toString() << endl;

            if (msg.value == "1")
            {
                if (msg.id == "bu0")
                {
                    alarm.arm();
                }

                else if (msg.id == "bu1")
                {
                    alarm.disarm();
                }

                else if (msg.id == "bu2")
                {
                    alarm.reset();
                }
            }
        }

        alarm.update();

        sleep_ms(10);
    }

    return 0;
}