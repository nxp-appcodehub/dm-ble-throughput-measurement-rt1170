/*
 * Copyright (c) 2015-2016 Intel Corporation
 * Copyright 2021-2023, 2024 NXP
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <errno/errno.h>
#include <toolchain.h>
#include <porting.h>

#include <bluetooth/bluetooth.h>
#include <bluetooth/hci.h>
#include <bluetooth/conn.h>
#include <bluetooth/uuid.h>
#include <bluetooth/gatt.h>
#include <custom_service.h>
#include <fsl_debug_console.h>
#include <host_msd_fatfs.h>

#if defined(APP_LOWPOWER_ENABLED) && (APP_LOWPOWER_ENABLED > 0)
#include "PWR_Interface.h"
#include "fwk_platform_lowpower.h"
#endif /* APP_LOWPOWER_ENABLED */

#if defined(APP_MEM_POWER_OPT) && (APP_MEM_POWER_OPT > 0)
#include "fsl_mmc.h"
#include "sdmmc_config.h"
#endif /* APP_MEM_POWER_OPT */

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
 static void connected(struct bt_conn *conn, uint8_t err);
 static void disconnected(struct bt_conn *conn, uint8_t reason);

/*******************************************************************************
 * Variables
 ******************************************************************************/
#define BT_UUID_CUS_SER_1_VAL 0x1AA1

struct bt_conn *default_conn;

static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL,
              BT_UUID_16_ENCODE(BT_UUID_CUS_SER_1_VAL),
              BT_UUID_16_ENCODE(BT_UUID_DIS_VAL)),
};

#if CONFIG_BT_SMP
static void security_changed(struct bt_conn *conn, bt_security_t level, enum bt_security_err err)
{
    char addr[BT_ADDR_LE_STR_LEN];

    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

    PRINTF("Security changed: %s level %u (error %d)\n", addr, level, err);
    struct bt_conn_le_data_len_param data_len_params = {
            .tx_max_len = 251,  // Maximum transmission length
            .tx_max_time = 2120 // Transmission time in microseconds
        };

        int err1 = bt_conn_le_data_len_update(conn, &data_len_params);
        if (err1)
        {
        	PRINTF("Failed to update LE Data Length: %d\n", err);
        } else
        {
        	PRINTF("LE Data Length update initiated\n");
        }
}

static void auth_passkey_display(struct bt_conn *conn, unsigned int passkey)
{
    char addr[BT_ADDR_LE_STR_LEN];

    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

    PRINTF("Passkey for %s: %06u\n", addr, passkey);
}

static void auth_cancel(struct bt_conn *conn)
{
    char addr[BT_ADDR_LE_STR_LEN];

    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

    PRINTF("Pairing cancelled: %s\n", addr);
}
#endif
static struct bt_conn_cb conn_callbacks = {
    .connected = connected,
    .disconnected = disconnected,
#if CONFIG_BT_SMP
    .security_changed = security_changed,
#endif
};

#if CONFIG_BT_SMP
static struct bt_conn_auth_cb auth_cb_display = {
    .passkey_display = auth_passkey_display,
    .passkey_entry = NULL,
    .cancel = auth_cancel,
};
#endif

#if defined(APP_MEM_POWER_OPT) && (APP_MEM_POWER_OPT > 0)
extern mmc_card_t g_mmc;
#endif /* APP_MEM_POWER_OPT */

/*******************************************************************************
 * Code
 ******************************************************************************/
static void connected(struct bt_conn *conn, uint8_t err)
{
    char addr[BT_ADDR_LE_STR_LEN];
    bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

    if (err)
    {
        PRINTF("Failed to connect to %s (err %u)\n", addr, err);
    }
    else
    {
        PRINTF("Connected to peer: %s\n", addr);
        struct bt_le_conn_param *param;
            	param = BT_LE_CONN_PARAM(6, 6, 0, 400); // Min and Max interval set to 7.5 ms, latency 0, timeout 4s
        	    err = bt_conn_le_param_update(conn, param);
        		if (err) {
        			printf("Failed to update connection parameters (err %d)\n", err);
        		} else {
        			printf("Connection parameters update initiated\n");
        		}
#if CONFIG_BT_SMP
        if (bt_conn_set_security(conn, BT_SECURITY_L2))
        {
            PRINTF("Failed to set security\n");
        }
#endif



    }
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
    PRINTF("Disconnected (reason 0x%02x)\n", reason);

    if (default_conn) {
        bt_conn_unref(default_conn);
        default_conn = NULL;
    }
}

static void bt_ready(int err)
{
    if (err)
    {
        PRINTF("Bluetooth init failed (err %d)\n", err);
        return;
    }

#if (defined(CONFIG_BT_SETTINGS) && (CONFIG_BT_SETTINGS > 0))
    settings_load();
#endif /* CONFIG_BT_SETTINGS */

    PRINTF("Bluetooth initialized\n");

    bt_conn_cb_register(&conn_callbacks);

#if CONFIG_BT_SMP
    bt_conn_auth_cb_register(&auth_cb_display);
#endif

#if defined(APP_LOWPOWER_ENABLED) && (APP_LOWPOWER_ENABLED > 0) && (!defined(RW612_SERIES))
    /* Initialize and configure the lowpower feature of controller. */
    PLATFORM_ControllerLowPowerInit();
#endif /* APP_LOWPOWER_ENABLED */

    err = bt_le_adv_start(BT_LE_ADV_CONN_NAME, ad, ARRAY_SIZE(ad), NULL, 0);
    if (err)
    {
        PRINTF("Advertising failed to start (err %d)\n", err);
        return;
    }

    PRINTF("Advertising successfully started\n");

#if defined(APP_LOWPOWER_ENABLED) && (APP_LOWPOWER_ENABLED > 0)
    /* Release the WFI constraint, and allow the device to go to DeepSleep to allow for better power saving. */
    PWR_ReleaseLowPowerModeConstraint(PWR_WFI);
    PWR_SetLowPowerModeConstraint(APP_LOW_POWER_MODE);
#endif /* APP_LOWPOWER_ENABLED */
}

void BLE_Throughput_measurement_TASK(void *pvParameters)
{
    int err;

#if defined(APP_MEM_POWER_OPT) && (APP_MEM_POWER_OPT > 0)
    MMC_Init(&g_mmc);
#endif /* APP_MEM_POWER_OPT */

    PRINTF("BLE Throughput measurement demo start...\n");
    err = bt_enable(bt_ready);
    if (err)
    {
        PRINTF("Bluetooth init failed (err %d)\n", err);
        while (1)
        {
            vTaskDelay(2000);
        }
    }

    while(1)
    {
        vTaskDelay(1);
        send_notification_and_indication();
    }
}
static void mtu_exchange_complete(struct bt_conn *conn, uint8_t err, struct bt_gatt_exchange_params *params)
{
    if (err) {
        PRINTF("MTU exchange failed (err %u)\n", err);
    } else {
        PRINTF("MTU exchange successful. MTU size: %u\n", bt_gatt_get_mtu(conn));
    }
}

