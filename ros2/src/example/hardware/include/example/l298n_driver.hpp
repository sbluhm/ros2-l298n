#ifndef EXAMPLE__L298N_DRIVER_HPP
#define EXAMPLE__L298N_DRIVER_HPP

// #include <cstring>
#include <sstream>
// #include <cstdlib>
#include <iostream>


#include <rpi_pwm.h>
#include <gpiod.h>
#include <thread>
#include <stop_token>

#define CHIP_NAME "gpiochip0"        // Adjust based on your GPIO chip (use `gpiodetect`)
#define IN1 7              // GPIO6 as output
#define IN2 1             //
#define IN3 5         // GPIO26 as input
#define IN4 25        // GPIO11 as input

#define PWM_FREQUENCY 10000

class l298n_Driver
{

public:
  l298n_Driver() {
    instance_ = this;
  }

  int connect()
  {
    chip = gpiod_chip_open_by_name(CHIP_NAME);
    if (!chip) {
	std::cerr << "[ERROR] Failed to open GPIO chip: " << CHIP_NAME << "\n";
        return 1;
    }

// Motor A
    in1 = gpiod_chip_get_line(chip, IN1);
    if (!in1 || gpiod_line_request_output(in1, "gpio_output", 0) < 0) {
        std::cerr << "[ERROR] Failed to configure IN1 line\n";
	return 1;
    }
    in2 = gpiod_chip_get_line(chip, IN2);
    if (!in2 || gpiod_line_request_output(in2, "gpio_output", 0) < 0) {
        std::cerr << "[ERROR] Failed to configure IN2 line\n";
        return 1;
    }
    pwm_a.start(8, PWM_FREQUENCY, 0); // PWM on Channel 1 / GPIO8

// Motor B
    in3 = gpiod_chip_get_line(chip, IN3);
    if (!in3 || gpiod_line_request_output(in3, "gpio_output", 0) < 0) {
        std::cerr << "[ERROR] Failed to configure IN3 line\n";
        return 1;
    }
    in4 = gpiod_chip_get_line(chip, IN4);
    if (!in1 || gpiod_line_request_output(in4, "gpio_output", 0) < 0) {
        std::cerr << "[ERROR] Failed to configure IN4 line\n";
        return 1;
    }
    pwm_b.start(12, PWM_FREQUENCY, 0); // PWM on Channel 0 / GPIO12
					   
    std::cout << "[INFO] L298N_Driver successfully connected.\n";
    return 0;
  }

  void disconnect()
  {
    pwm_a.stop();
    pwm_b.stop();
    gpiod_line_release(in1);
    gpiod_line_release(in2);
    gpiod_line_release(in3);
    gpiod_line_release(in4);
    gpiod_chip_close(chip);
  }

  void set_motor_values(double speed_a, double speed_b)
  {
    const float MIN_SPEED_A = 0.0f;
    const float MIN_SPEED_B = 0.0f;

    // MOTOR A
    if (in1 && gpiod_line_is_requested(in1) && in2 && gpiod_line_is_requested(in2)) {
        if( speed_a < 0 ) {
            gpiod_line_set_value(in1, 1);
	    gpiod_line_set_value(in2, 0);
	} else if (speed_a == 0) {
	    gpiod_line_set_value(in1, 0);
            gpiod_line_set_value(in2, 0);
        } else {
	    gpiod_line_set_value(in1, 0);
            gpiod_line_set_value(in2, 1);
        }
    } else {
        std::cerr << "[ERROR] IN1 or IN2  line is not valid or not requested.\n";
    }

    if( speed_a >= MIN_SPEED_A ) {
        pwm_a.setDutyCycle((float)speed_a);
    } else {
	pwm_a.setDutyCycle(0.0);
    }
//    std::cout << "PIN13 PWM: " << PWM_FREQUENCY << " - Input: " << left << " - Result: " << result << std::endl;

    // RIGHT MOTOR
    if (in1 && gpiod_line_is_requested(in1) && in2 && gpiod_line_is_requested(in2)) {
        if( speed_b < 0 ) {
            gpiod_line_set_value(in3, 1);
            gpiod_line_set_value(in4, 0);
        } else if (speed_b == 0) {
            gpiod_line_set_value(in3, 0);
            gpiod_line_set_value(in4, 0);
        } else {
            gpiod_line_set_value(in3, 0);
            gpiod_line_set_value(in4, 1);
        }
    } else {
        std::cerr << "[ERROR] IN3 or IN4 line is not valid or not requested.\n";
    }

    if( speed_b >= MIN_SPEED_B ) {
	pwm_b.setDutyCycle((float)speed_b);
    } else {
	pwm_b.setDutyCycle(0.0);
    }
//    std::cout << "PIN12 PWM: " << PWM_FREQUENCY << " - Input: " << right << " - Result: " << result << std::endl;
  }

  ~l298n_Driver() {
    disconnect();
  }

private:
  gpiod_chip* chip = nullptr;
  gpiod_line* in1 = nullptr;
  gpiod_line* in2 = nullptr;
  gpiod_line* in3 = nullptr;
  gpiod_line* in4 = nullptr;

  static l298n_Driver* instance_;
  RPI_PWM pwm_a;
  RPI_PWM pwm_b;

  l298n_Driver(const l298n_Driver&) = delete;
  l298n_Driver& operator=(const l298n_Driver&) = delete;
};

#endif // EXAMPLE__L298N_DRIVER_HPP
