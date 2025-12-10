#include "main.h"
#include "spi.h"
#include "gpio.h"

void ad4351_write_reg(uint32_t val)
{
    HAL_GPIO_WritePin(SPI_NS_GPIO_Port, SPI_NS_Pin, GPIO_PIN_RESET);
    uint32_t tx_data = ((val & 0xFFFF) << 16) | ((val & 0xFFFF0000) >> 16);
    HAL_SPI_Transmit(&hspi1, (uint8_t *)&tx_data, 2, 1000);
    HAL_GPIO_WritePin(SPI_NS_GPIO_Port, SPI_NS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LE_GPIO_Port, LE_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LE_GPIO_Port, LE_Pin, GPIO_PIN_RESET);
}

void SystemClock_Config(void);

int main(void)
{
    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();
    /* Configure the system clock */
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_SPI1_Init();
    // uint32_t r[] = {
    //     0x330010,
    //     0x8029,
    //     0x4E02,
    //     0x4B3,
    //     0xEC8024,
    //     0x580005,
    // };

    uint32_t r[] = {
        0x5000000,
        0x8011,
        0x64E42,
        0x4B3,
        0xE0A024,
        0x580005,
    };

    // uint32_t r[] = {
    //     0x3F0020U,
    //     0x80083E9U,
    //     0x4E42U,
    //     0x4B3U,
    //     0x9C803C,
    //     0x580005U,
    // };

    HAL_Delay(1000);

    for (uint32_t i = 0; i < 6; i++) {
        ad4351_write_reg(r[i]);
    }
    HAL_Delay(1000);

    for (uint32_t i = 0; i < 6; i++) {
        ad4351_write_reg(r[i]);
    }
    HAL_Delay(1000);
    /* Infinite loop */
    while (1) {
        HAL_Delay(100);
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK) {
        Error_Handler();
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
    }
}
