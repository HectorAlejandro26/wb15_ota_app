/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    App/p2p_server_app.c
  * @author  MCD Application Team
  * @brief   Peer to peer Server Application
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "app_common.h"
#include "dbg_trace.h"
#include "ble.h"
#include "p2p_server_app.h"
#include "stm32_seq.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private defines ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macros -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
static uint8_t blink_timer_id;
static Led_TypeDef active_led = LED_BLUE;
static uint8_t speed_idx = 2U; /* 500 ms por defecto */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
static void Blink_Timer_Callback(void);
/* USER CODE END PFP */

/* Functions Definition ------------------------------------------------------*/
void P2PS_STM_App_Notification(P2PS_STM_App_Notification_evt_t *pNotification)
{
/* USER CODE BEGIN P2PS_STM_App_Notification_1 */

/* USER CODE END P2PS_STM_App_Notification_1 */
  switch(pNotification->P2P_Evt_Opcode)
  {
/* USER CODE BEGIN P2PS_STM_App_Notification_P2P_Evt_Opcode */
#if (BLE_CFG_OTA_REBOOT_CHAR != 0)
    case P2PS_STM_BOOT_REQUEST_EVT:
      *(uint32_t *)SRAM1_BASE = *(uint32_t *)pNotification->DataTransfered.pPayload;
      NVIC_SystemReset();
      break;
#endif
/* USER CODE END P2PS_STM_App_Notification_P2P_Evt_Opcode */

    case P2PS_STM__NOTIFY_ENABLED_EVT:
/* USER CODE BEGIN P2PS_STM__NOTIFY_ENABLED_EVT */

/* USER CODE END P2PS_STM__NOTIFY_ENABLED_EVT */
      break;

    case P2PS_STM_NOTIFY_DISABLED_EVT:
/* USER CODE BEGIN P2PS_STM_NOTIFY_DISABLED_EVT */

/* USER CODE END P2PS_STM_NOTIFY_DISABLED_EVT */
      break;

    case P2PS_STM_WRITE_EVT:
/* USER CODE BEGIN P2PS_STM_WRITE_EVT */
      {
        uint32_t time_ms = 0U;
        const uint8_t *payload = pNotification->DataTransfered.pPayload;
        uint8_t len = pNotification->DataTransfered.Length;

        if (len >= 3U &&
            (payload[0] == 'O' || payload[0] == 'o') &&
            (payload[1] == 'T' || payload[1] == 't') &&
            (payload[2] == 'A' || payload[2] == 'a'))
        {
          APP_Enter_OTA_Mode();
        }
        else if (len >= 2U && payload[0] == 0x02U)
        {
          /* Modo HEX: 02 <pasos de 50 ms> */
          time_ms = (uint32_t)payload[1] * 50U;
        }
        else if (len >= 1U && payload[0] >= '0' && payload[0] <= '9')
        {
          /* Modo texto ASCII desde Serial Bluetooth Terminal (ej. "500") */
          for (uint8_t i = 0U; i < len && payload[i] >= '0' && payload[i] <= '9'; i++)
          {
            time_ms = (time_ms * 10U) + (uint32_t)(payload[i] - '0');
          }
        }

        if (time_ms > 0U)
        {
          if (time_ms < 50U)
          {
            time_ms = 50U;
          }
          HW_TS_Stop(blink_timer_id);
          HW_TS_Start(blink_timer_id, (time_ms * 1000U) / CFG_TS_TICK_VAL);
        }
      }
/* USER CODE END P2PS_STM_WRITE_EVT */
      break;

    default:
/* USER CODE BEGIN P2PS_STM_App_Notification_default */

/* USER CODE END P2PS_STM_App_Notification_default */
      break;
  }
/* USER CODE BEGIN P2PS_STM_App_Notification_2 */

/* USER CODE END P2PS_STM_App_Notification_2 */
  return;
}

void P2PS_APP_Notification(P2PS_APP_ConnHandle_Not_evt_t *pNotification)
{
/* USER CODE BEGIN P2PS_APP_Notification_1 */

/* USER CODE END P2PS_APP_Notification_1 */
  switch(pNotification->P2P_Evt_Opcode)
  {
/* USER CODE BEGIN P2PS_APP_Notification_P2P_Evt_Opcode */

/* USER CODE END P2PS_APP_Notification_P2P_Evt_Opcode */
  case PEER_CONN_HANDLE_EVT :
/* USER CODE BEGIN PEER_CONN_HANDLE_EVT */

/* USER CODE END PEER_CONN_HANDLE_EVT */
    break;

    case PEER_DISCON_HANDLE_EVT :
/* USER CODE BEGIN PEER_DISCON_HANDLE_EVT */

/* USER CODE END PEER_DISCON_HANDLE_EVT */
    break;

    default:
/* USER CODE BEGIN P2PS_APP_Notification_default */

/* USER CODE END P2PS_APP_Notification_default */
      break;
  }
/* USER CODE BEGIN P2PS_APP_Notification_2 */

/* USER CODE END P2PS_APP_Notification_2 */
  return;
}

void P2PS_APP_Init(void)
{
/* USER CODE BEGIN P2PS_APP_Init */
  HW_TS_Create(CFG_TIM_PROC_ID_ISR, &blink_timer_id, hw_ts_Repeated, Blink_Timer_Callback);
  HW_TS_Start(blink_timer_id, (500U * 1000U) / CFG_TS_TICK_VAL);
/* USER CODE END P2PS_APP_Init */
  return;
}

/* USER CODE BEGIN FD */
void APP_Blink_NextSpeed(void)
{
  static const uint32_t speeds_ms[] = {100U, 250U, 500U, 1000U};
  speed_idx = (uint8_t)((speed_idx + 1U) % (sizeof(speeds_ms) / sizeof(speeds_ms[0])));
  HW_TS_Stop(blink_timer_id);
  HW_TS_Start(blink_timer_id, (speeds_ms[speed_idx] * 1000U) / CFG_TS_TICK_VAL);
}

void APP_Blink_NextLed(void)
{
  static const Led_TypeDef leds[] = {LED_BLUE, LED_GREEN, LED_RED};
  static uint8_t led_idx = 0U;

  BSP_LED_Off(active_led);
  led_idx = (uint8_t)((led_idx + 1U) % (sizeof(leds) / sizeof(leds[0])));
  active_led = leds[led_idx];
}

void APP_Enter_OTA_Mode(void)
{
  /* byte0=0x01 (OTA), byte1=0x0E (sector 14 = 0x08007000), byte2=0x37 (55 sectores) */
  *(uint32_t *)SRAM1_BASE = 0x00370E01U;
  NVIC_SystemReset();
}
/* USER CODE END FD */

/*************************************************************
 *
 * LOCAL FUNCTIONS
 *
 *************************************************************/
/* USER CODE BEGIN FD_LOCAL_FUNCTIONS*/
static void Blink_Timer_Callback(void)
{
  BSP_LED_Toggle(active_led);
}
/* USER CODE END FD_LOCAL_FUNCTIONS*/
