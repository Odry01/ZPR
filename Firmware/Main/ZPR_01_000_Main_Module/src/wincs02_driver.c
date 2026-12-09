/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    wincs02_driver.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "wincs02_driver.h"

#include "system/wifi/sys_wincs_wifi_service.h"
#include "system/mqtt/sys_wincs_mqtt_service.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************



// *****************************************************************************

WINCS02_DRIVER_DATA wincs02_driverData;
WINCS02_PAYLOAD_DATA wincs02_payloadData;

static SYS_WINCS_WIFI_PARAM_t WIFI_CONFIG = {
    .mode = SYS_WINCS_WIFI_DEVMODE,
    .ssid = SYS_WINCS_WIFI_STA_SSID,
    .passphrase = SYS_WINCS_WIFI_STA_PWD,
    .security = SYS_WINCS_WIFI_STA_SECURITY,
    .autoConnect = SYS_WINCS_WIFI_STA_AUTOCONNECT
};

static SYS_WINCS_MQTT_CFG_t MQTT_CONFIG = {
    .url = SYS_WINCS_MQTT_CLOUD_URL,
    .port = SYS_WINCS_MQTT_CLOUD_PORT,
    .clientId = SYS_WINCS_MQTT_CLIENT_ID,
    .username = SYS_WINCS_MQTT_CLOUD_USER_NAME,
    .password = SYS_WINCS_MQTT_PASSWORD,
    .tlsIdx = SYS_WINCS_MQTT_TLS_ENABLE,
    .protoVer = SYS_WINCS_MQTT_PROTO_VERSION,
    .cleanSession = SYS_WINCS_MQTT_CLEAN_SESSION,
    .keepAliveTime = SYS_WINCS_MQTT_KEEP_ALIVE_TIME
};

static SYS_WINCS_MQTT_FRAME_t MQTT_PUBLISH = {
    .topic = SYS_WINCS_MQTT_PUB_TOPIC_NAME,
    .message = wincs02_driverData.MQTT_MESSAGE,
    .qos = SYS_WINCS_MQTT_PUB_MSG_QOS_TYPE,
    .retain = SYS_WINCS_MQTT_PUB_MSG_RETAIN,
    .protoVer = SYS_WINCS_MQTT_PROTO_VERSION
};

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

SYS_WINCS_WIFI_CALLBACK_t WINCS02_DRIVER_WIFI_Callback(SYS_WINCS_WIFI_EVENT_t EVENT, SYS_WINCS_WIFI_HANDLE_t WIFI_HANDLE)
{
    switch (EVENT)
    {
        case SYS_WINCS_WIFI_REG_DOMAIN_SET_ACK:
        {
            wincs02_driverData.REG_DOMAIN_SET = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_REG_DOMAIN_SET_ACK\r\n");
            break;
        }

        case SYS_WINCS_WIFI_CONNECTED:
        {
            wincs02_driverData.WIFI_CONNECT_STATUS = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_CONNECTED\r\n");
            break;
        }

        case SYS_WINCS_WIFI_DISCONNECTED:
        {
            wincs02_driverData.WIFI_CONNECT_STATUS = false;
            wincs02_driverData.IPV4_ADDRESS_ASSIGN_STATUS = false;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_DISCONNECTED\r\n");
            break;
        }

        case SYS_WINCS_WIFI_DHCP_IPV4_COMPLETE:
        {
            wincs02_driverData.IPV4_ADDRESS_ASSIGN_STATUS = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_DHCP_IPV4_COMPLETE\r\n");
            break;
        }

        case SYS_WINCS_WIFI_CONNECT_FAILED:
        {
            wincs02_driverData.WIFI_CONNECT_STATUS = false;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_CONNECT_FAILED\r\n");
            break;
        }

        case SYS_WINCS_WIFI_ERROR:
        {
            wincs02_driverData.WIFI_CONNECT_STATUS = false;
            wincs02_driverData.IPV4_ADDRESS_ASSIGN_STATUS = false;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_WIFI_ERROR\r\n");
            break;
        }

        default:
        {
            break;
        }
    }
    return SYS_WINCS_PASS;
}

SYS_WINCS_MQTT_CALLBACK_t WINCS02_DRIVER_MQTT_Callback(SYS_WINCS_MQTT_EVENT_t EVENT, SYS_WINCS_MQTT_HANDLE_t MQTT_HANDLE)
{
    switch (EVENT)
    {
        case SYS_WINCS_MQTT_CONNECTED:
        {
            wincs02_driverData.MQTT_CONNECT_STATUS = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_CONNECTED\r\n");
            break;
        }

        case SYS_WINCS_MQTT_DISCONNECTED:
        {
            wincs02_driverData.MQTT_CONNECT_STATUS = false;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_DISCONNECTED\r\n");
            break;
        }

        case SYS_WINCS_MQTT_PUBLISH_ACK:
        {
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_PUBLISH_ACK\r\n");
            break;
        }

        case SYS_WINCS_MQTT_PUBLISH_MSG_ACK:
        {
            wincs02_driverData.MQTT_PUBLISH_COMPLETE = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_PUBLISH_MSG_ACK\r\n");
            break;
        }

        case SYS_WINCS_MQTT_SUBCRIBE_ACK:
        {
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_SUBCRIBE_ACK\r\n");
            break;
        }

        case SYS_WINCS_MQTT_SUBCRIBE_MSG:
        {
            wincs02_driverData.MQTT_SUBSCRIBE_COMPLETE = true;
            //            SYS_CONSOLE_MESSAGE("SYS_WINCS_MQTT_SUBCRIBE_MSG\r\n");
            break;
        }

        case SYS_WINCS_MQTT_ERROR:
        {
            wincs02_driverData.MQTT_CONNECT_STATUS = false;
            break;
        }

        default:
        {
            break;
        }
    }
    return SYS_WINCS_PASS;
}

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************

bool WINCS02_DRIVER_Get_Task_Start_Status(void)
{
    return (wincs02_driverData.WINCS02_TASK_START);
}

void WINCS02_DRIVER_Set_Task_Start_Status(bool STATUS)
{
    wincs02_driverData.WINCS02_TASK_START = STATUS;
}

bool WINCS02_DRIVER_Get_Task_Completed_Status(void)
{
    return (wincs02_driverData.WINCS02_TASK_COMPLETED);
}

void WINCS02_DRIVER_Set_Task_Completed_Status(bool STATUS)
{
    wincs02_driverData.WINCS02_TASK_COMPLETED = STATUS;
}

void WINCS02_DRIVER_Set_App_Data(uint32_t MCU_SN_0, uint32_t MCU_SN_1, uint32_t MCU_SN_2, uint32_t MCU_SN_3, float FW_VERSION)
{
    wincs02_payloadData.MCU_SN_0 = MCU_SN_0;
    wincs02_payloadData.MCU_SN_1 = MCU_SN_1;
    wincs02_payloadData.MCU_SN_2 = MCU_SN_2;
    wincs02_payloadData.MCU_SN_3 = MCU_SN_3;
    wincs02_payloadData.FW_VERSION = FW_VERSION;
}

void WINCS02_DRIVER_Set_Battery_Data(float BATTERY_VOLTAGE)
{
    wincs02_payloadData.BATTERY_VOLTAGE = BATTERY_VOLTAGE;
}

void WINCS02_DRIVER_Set_SHT4X_Data(float CELSIUS_TEMPERATURE, float FAHRENHEIT_TEMPERATURE, float HUMIDITY)
{
    wincs02_payloadData.CELSIUS_TEMPERATURE = CELSIUS_TEMPERATURE;
    wincs02_payloadData.FAHRENHEIT_TEMPERATURE = FAHRENHEIT_TEMPERATURE;
    wincs02_payloadData.HUMIDITY = HUMIDITY;
}

void WINCS02_DRIVER_Set_Message_Payload(void)
{ 
    snprintf
            (
             wincs02_driverData.MQTT_MESSAGE,
             sizeof (wincs02_driverData.MQTT_MESSAGE),
             "%lX%lX%lX%lX;%.2f;3;%.2f;%.2f;%.2f;",
             wincs02_payloadData.MCU_SN_0, wincs02_payloadData.MCU_SN_1, wincs02_payloadData.MCU_SN_2, wincs02_payloadData.MCU_SN_3, wincs02_payloadData.FW_VERSION, wincs02_payloadData.BATTERY_VOLTAGE, wincs02_payloadData.CELSIUS_TEMPERATURE, wincs02_payloadData.HUMIDITY
             );
}

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

void WINCS02_DRIVER_Initialize(void)
{
    wincs02_driverData.state = WINCS02_DRIVER_STATE_INIT;
    wincs02_driverData.WINCS02_HANDLE = DRV_HANDLE_INVALID;
}

void WINCS02_DRIVER_Tasks(void)
{
    switch (wincs02_driverData.state)
    {
        case WINCS02_DRIVER_STATE_INIT:
        {
            //            SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_INIT\r\n");
            wincs02_driverData.state = WINCS02_DRIVER_STATE_CHECK_DRIVER_STATUS;
            break;
        }

        case WINCS02_DRIVER_STATE_CHECK_DRIVER_STATUS:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_GET_DRV_STATUS, &wincs02_driverData.WINCS02_STATUS) == SYS_WINCS_PASS)
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_BOOT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_BOOT:
        {
            if (wincs02_driverData.WINCS02_STATUS == SYS_STATUS_READY)
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_OPEN_DRIVER;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_CHECK_DRIVER_STATUS;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_OPEN_DRIVER:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_OPEN_DRIVER, &wincs02_driverData.WINCS02_HANDLE) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_OPEN_DRIVER\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WIFI_CALLBACK_REGISTER;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WIFI_CALLBACK_REGISTER:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_SET_CALLBACK, SYS_WINCS_WIFI_CallbackHandler) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WIFI_CALLBACK_REGISTER\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_MQTT_CALLBACK_REGISTER;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_MQTT_CALLBACK_REGISTER:
        {
            if (SYS_WINCS_MQTT_SrvCtrl(SYS_WINCS_MQTT_SET_CALLBACK, SYS_WINCS_MQTT_CallbackHandler) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_MQTT_CALLBACK_REGISTER\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_SET_REG_DOMAIN;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_SET_REG_DOMAIN:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_SET_REG_DOMAIN, SYS_WINCS_WIFI_COUNTRYCODE) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_SET_REG_DOMAIN\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_SET_REG_DOMAIN;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_SET_REG_DOMAIN:
        {
            if (wincs02_driverData.REG_DOMAIN_SET == true)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_SET_REG_DOMAIN\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WIFI_CFG;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WIFI_CFG:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_SET_PARAMS, &WIFI_CONFIG) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WIFI_CFG\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_MQTT_CFG;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_MQTT_CFG:
        {
            if (SYS_WINCS_MQTT_SrvCtrl(SYS_WINCS_MQTT_CONFIG, &MQTT_CONFIG) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_MQTT_CFG\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_IDLE;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_IDLE:
        {
            if (WINCS02_DRIVER_Get_Task_Start_Status() == true)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_IDLE\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_EXIT_POWER_SAVE_MODE;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_EXIT_POWER_SAVE_MODE:
        {
            if (WDRV_WINC_WifiPowerSaveEnableSet(wincs02_driverData.WINCS02_HANDLE, false) == WDRV_WINC_STATUS_OK)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_EXIT_POWER_SAVE_MODE\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WIFI_CONNECT;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WIFI_CONNECT:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_STA_CONNECT, &WIFI_CONFIG) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WIFI_CONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_IPV4;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_IPV4:
        {
            if (wincs02_driverData.IPV4_ADDRESS_ASSIGN_STATUS == true)
            {
                wincs02_driverData.IPV4_ADDRESS_ASSIGN_STATUS = false;
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_CONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_MQTT_CONNECT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_MQTT_CONNECT:
        {
            if (SYS_WINCS_MQTT_SrvCtrl(SYS_WINCS_MQTT_CONNECT, &MQTT_CONFIG) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_MQTT_CONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_CONNECT;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_CONNECT:
        {
            if (wincs02_driverData.MQTT_CONNECT_STATUS == true)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_CONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_SET_MQTT_PUBLISH_PAYLOAD;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_SET_MQTT_PUBLISH_PAYLOAD:
        {
            WINCS02_DRIVER_Set_Message_Payload();
            //            SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_SET_MQTT_PUBLISH_PAYLOAD\r\n");
            wincs02_driverData.state = WINCS02_DRIVER_STATE_MQTT_PUBLISH;
            break;
        }

        case WINCS02_DRIVER_STATE_MQTT_PUBLISH:
        {
            if (SYS_WINCS_MQTT_SrvCtrl(SYS_WINCS_MQTT_PUBLISH, &MQTT_PUBLISH) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_MQTT_PUBLISH\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_PUBLISH;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_PUBLISH:
        {
            if (wincs02_driverData.MQTT_PUBLISH_COMPLETE == true)
            {
                wincs02_driverData.MQTT_PUBLISH_COMPLETE = false;
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_PUBLISH\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_MQTT_DISCONNECT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_MQTT_DISCONNECT:
        {
            if (SYS_WINCS_MQTT_SrvCtrl(SYS_WINCS_MQTT_DISCONNECT, NULL) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_MQTT_DISCONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_DISCONNECT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_DISCONNECT:
        {
            if (wincs02_driverData.MQTT_CONNECT_STATUS == false)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_MQTT_DISCONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WIFI_DISCONNECT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WIFI_DISCONNECT:
        {
            if (SYS_WINCS_WIFI_SrvCtrl(SYS_WINCS_WIFI_STA_DISCONNECT, NULL) == SYS_WINCS_PASS)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WIFI_DISCONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_WAIT_FOR_WIFI_DISCONNECT;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_WAIT_FOR_WIFI_DISCONNECT:
        {
            if (wincs02_driverData.WIFI_CONNECT_STATUS == false)
            {
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_WAIT_FOR_WIFI_DISCONNECT\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ENTER_POWER_SAVE_MODE;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_ENTER_POWER_SAVE_MODE:
        {
            if (WDRV_WINC_WifiPowerSaveEnableSet(wincs02_driverData.WINCS02_HANDLE, true) == WDRV_WINC_STATUS_OK)
            {
                WINCS02_DRIVER_Set_Task_Completed_Status(true);
                //                SYS_CONSOLE_MESSAGE("WINCS02_DRIVER_STATE_ENTER_POWER_SAVE_MODE\r\n");
                wincs02_driverData.state = WINCS02_DRIVER_STATE_IDLE;
            }
            else
            {
                wincs02_driverData.state = WINCS02_DRIVER_STATE_ERROR;
            }
            break;
        }

        case WINCS02_DRIVER_STATE_ERROR:
        {
            APP_Set_SPI_Error_Status(true);
            TIMER_DRIVER_Start_Error_TMR();
            wincs02_driverData.state = WINCS02_DRIVER_STATE_IDLE;
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************
 End of File
 */