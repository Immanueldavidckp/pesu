/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: BLDC MOTOR DIRECTION — STM32F405RGT6 (LAB 12)
Same program as Experiment 10; only the sign of profile_rpm[] changes. Direction-related parts shown. */
#define RPM_MIN -2000 //-1000//
#define RPM_MAX 2000  // 1000 //
/* Experiment 12: negative speeds = reverse direction (Experiment 10 uses the positive values) */
static const int16_t profile_rpm[] = {-500, -1000, -1500, -2000, -1500, -1000};
const uint8_t comm_table[8] = {0xFF, 5, 3, 4, 1, 0, 2, 0xFF};
const uint8_t comm_table_rev[8] = {0xFF, 2, 0, 1, 4, 3, 5, 0xFF};

/* target_rpm -> duty and direction */
static void Motor_SetSpeed(int16_t rpm)
{
    if (rpm > RPM_MAX)
        rpm = RPM_MAX;
    if (rpm < RPM_MIN)
        rpm = RPM_MIN;
    target_rpm = rpm;
    duty = Duty_FromRPM(rpm);
    dir = (rpm >= 0) ? -1 : 1;
}

/* Enable the gate driver and energise the step for the rotor's present
* position, so the motor starts from standstill without a push. */
static void Motor_Start(void)
{
    uint8_t hall;
    uint8_t step;
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    motor_running = 1;
    hall = Motor_ReadHall();
    last_hall = hall;
    if (hall != 0 && hall != 7)
    {
        step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
}

/* All six FETs off, gate driver off: the motor coasts to a stop */
static void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
    motor_running = 0;
}

/* main loop — commutation on every valid Hall change */
/* Only commutate on a genuine, valid Hall transition */
if (hall != last_hall && hall != 0 && hall != 7)
{
    if (motor_running)
    {
        uint8_t step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
    last_hall = hall;
    last_edge = now;
    win_edges++;
}
/* Duty_FromRPM(), Motor_ReadHall(), Motor_Commutate(), the profile, stall check and speed measurement are identical to Experiment 10 */
/* End of File */
