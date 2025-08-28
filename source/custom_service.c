/*
 * Copyright (c) 2020 SixOctets Systems
 * Copyright (c) 2019 Aaron Tsui <aaron.tsui@outlook.com>
 * Copyright 2021-2022, 2024 NXP
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <errno/errno.h>
#include <toolchain.h>
#include <porting.h>
#include <fsl_debug_console.h>
#include <sys/byteorder.h>

#include <bluetooth/bluetooth.h>
#include <bluetooth/uuid.h>
#include <bluetooth/gatt.h>
#include <custom_service.h>

#define  BT_DIS_MANUF     "NXP"
#define BT_DIS_NAME      "BLE Demo"
#define BT_DIS_SN        "BLESN01"



#define BT_DIS_STR_MAX   (10U)

/*******************************************************************************
 * Variables
 ******************************************************************************/
static bool cccd_written;
static uint8_t indicating;
static struct bt_gatt_indicate_params ind_params;

static uint8_t manuf[BT_DIS_STR_MAX] = BT_DIS_MANUF;
static uint8_t name[BT_DIS_STR_MAX] = BT_DIS_NAME;
static uint8_t sn[BT_DIS_STR_MAX] = BT_DIS_SN;


static bool custom_cccd_written_notify,custom_cccd_written_indicate;

#define BT_CUS_CHAR1     "CUS CHAR1"
#define BT_CUS_CHAR2     "CUS CHAR2"
#define BT_CUS_CHAR3     "CUS CHAR3"

static uint8_t char_1[BT_DIS_STR_MAX] = BT_CUS_CHAR1;
static uint8_t char_2[BT_DIS_STR_MAX] = BT_CUS_CHAR2;
static uint8_t char_3[BT_DIS_STR_MAX] = BT_CUS_CHAR3;


TimerHandle_t throughput_timer;
volatile uint32_t frame_count = 0;
volatile uint32_t throughput = 0;
void init_throughput_timer();
void throuput_timer_stop();
void throughput_timer_callback(TimerHandle_t xTimer);


/**
 *  @brief Custom Characteristic Value
 */
#define BT_UUID_CUS_SER_1_VAL 0x1AA1
#define BT_UUID_CUS_SER_2_VAL 0x1BB1

#define BT_UUID_CUS_SER_1 \
	BT_UUID_DECLARE_16(BT_UUID_CUS_SER_1_VAL)
#define BT_UUID_CUS_SER_2 \
	BT_UUID_DECLARE_16(BT_UUID_CUS_SER_2_VAL)
/**
 *  @brief Custom Characteristic UUID value
 */
#define BT_UUID_CUS_CHAR_1_VAL 0xAABB
/**
 *  @briefCustom Characteristic UUID value Value
 */
#define BT_UUID_CUS_CHAR_1 \
	BT_UUID_DECLARE_16(BT_UUID_CUS_CHAR_1_VAL)
/**
 *  @brief Custom Characteristic UUID value
 */
#define BT_UUID_CUS_CHAR_2_VAL 0xCCDD
/**
 *  @briefCustom Characteristic UUID value Value
 */
#define BT_UUID_CUS_CHAR_2 \
	BT_UUID_DECLARE_16(BT_UUID_CUS_CHAR_2_VAL)
/**
 *  @brief Custom Characteristic UUID value
 */
#define BT_UUID_CUS_CHAR_3_VAL 0xEEFF
/**
 *  @briefCustom Characteristic UUID value Value
 */
#define BT_UUID_CUS_CHAR_3 \
	BT_UUID_DECLARE_16(BT_UUID_CUS_CHAR_3_VAL)


/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void htmc_ccc_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value);

static void indicate_cb(struct bt_conn *conn,
      struct bt_gatt_indicate_params *params, uint8_t err);

static ssize_t read_str(struct bt_conn *conn, const struct bt_gatt_attr *attr,
          void *buf, uint16_t len, uint16_t offset);


static void htmc_char1_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value);
static void htmc_char3_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value);
static ssize_t write_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                        const void *buf, uint16_t len, uint16_t offset, uint8_t flags);
/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* Device Information Service Declaration */
static BT_GATT_SERVICE_DEFINE(dev_info,
        BT_GATT_PRIMARY_SERVICE(BT_UUID_DIS),
        BT_GATT_CHARACTERISTIC(BT_UUID_DIS_MANUFACTURER_NAME, BT_GATT_CHRC_READ,
             BT_GATT_PERM_READ, read_str, NULL, manuf),
        BT_GATT_CHARACTERISTIC(BT_UUID_DIS_MODEL_NUMBER, BT_GATT_CHRC_READ,
             BT_GATT_PERM_READ, read_str, NULL, name),
        BT_GATT_CHARACTERISTIC(BT_UUID_DIS_SERIAL_NUMBER, BT_GATT_CHRC_READ,
             BT_GATT_PERM_READ, read_str, NULL, sn));

/* Custom service 1 Declaration */
static BT_GATT_SERVICE_DEFINE(service_1,
  BT_GATT_PRIMARY_SERVICE(BT_UUID_CUS_CHAR_1),
  BT_GATT_CHARACTERISTIC(BT_UUID_CUS_SER_1, BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
		  	  	  	  	  BT_GATT_PERM_READ,bt_gatt_attr_read , NULL, char_1),
  BT_GATT_CCC(htmc_char1_cfg_changed,
		          BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),
  BT_GATT_CHARACTERISTIC(BT_UUID_CUS_SER_2, BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE,
				  BT_GATT_PERM_READ | BT_GATT_PERM_WRITE, read_str, write_cb, char_2),
  );
/* Custom service 2 Declaration */
static BT_GATT_SERVICE_DEFINE(service_2,
  BT_GATT_PRIMARY_SERVICE(BT_UUID_CUS_CHAR_3),
  BT_GATT_CHARACTERISTIC(BT_UUID_CUS_CHAR_3, BT_GATT_CHRC_READ | BT_GATT_CHRC_INDICATE,
		  	  	  	  	  BT_GATT_PERM_READ, read_str, NULL, char_3),
  BT_GATT_CCC(htmc_char3_cfg_changed,
		          BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),

  );
/*******************************************************************************
 * Code
 ******************************************************************************/
static void htmc_ccc_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value)
{
    cccd_written = (value == BT_GATT_CCC_INDICATE) ? true : false;
}

static void htmc_char1_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value)
{

	custom_cccd_written_notify = (value == BT_GATT_CCC_NOTIFY) ? true : false;
	  if (custom_cccd_written_notify == true)
	  {
		  init_throughput_timer();
		  PRINTF("Notifications enabled for Characteristic 1\n");
	  }
	  else
	  {
		  throuput_timer_stop();
	    	PRINTF("Notifications disabled for Characteristic 1\n");
	  }
}
static void htmc_char3_cfg_changed(const struct bt_gatt_attr *attr,
         uint16_t value)
{
	custom_cccd_written_indicate = (value == BT_GATT_CCC_INDICATE) ? true : false;
if (custom_cccd_written_indicate == true) {
	PRINTF("Indications enabled for Characteristic 3\n");
   } else {
	   PRINTF("Indications disabled for Characteristic 3\n");
   }
}
/////////////////////////////////////////////////////////////////////////
static void indicate_cb(struct bt_conn *conn,
      struct bt_gatt_indicate_params *params, uint8_t err)
{
    PRINTF("Indication %s\n", err != 0U ? "fail" : "success");
    indicating = 0U;
}


void send_notification_and_indication(void)
{
	 static uint8_t dummy_data[513]; // Assuming 513 bytes payload based on MTU 517

	    // Fill dummy data with a pattern or fixed values
	if(dummy_data[1] != 0x01)
	{
		for (int i = 0; i < sizeof(dummy_data); i++)
		{
			dummy_data[i] = (uint8_t)(i & 0xFF);  // Example pattern
		}
	}
    static uint8_t notify_data[] = "1234";
    static uint8_t indicate_data[] = "4657";
    struct bt_gatt_notify_params notify_params = {
        .attr = &service_1.attrs[1],
        .data = dummy_data,
        .len = sizeof(dummy_data),
    };

    struct bt_gatt_indicate_params indicate_params = {
        .attr = &service_2.attrs[1],
        .func = NULL,
        .data = indicate_data,
        .len = sizeof(indicate_data),
    };

    if(custom_cccd_written_notify)
    {
		/* Send notification for Characteristic 1 */
		if (bt_gatt_notify_cb(NULL, &notify_params)) {

		}
		else
		{
			frame_count++;
		}
    }
    if(custom_cccd_written_indicate)
    {
		/* Send indication for Characteristic 3 */
		if (bt_gatt_indicate(NULL, &indicate_params)) {
			PRINTF("Failed to send indication\n");
		}
    }
}

static ssize_t write_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                        const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    uint8_t *value = attr->user_data; // Access the characteristic's current value.

    // Validate if the offset is within bounds.
    if (offset + len >BT_DIS_STR_MAX ) {
        return BT_GATT_ERR(BT_ATT_ERR_INVALID_OFFSET); // Return error if bounds are exceeded.
    }

    memset(value,'\0',BT_DIS_STR_MAX);
    // Copy the data from the buffer into the characteristic's user_data.
    memcpy(value + offset, buf, len);

    // Null-terminate the value if it represents a string.
    if (offset + len < sizeof(value)) {
        value[offset + len] = '\0';
    }
    PRINTF("Write length: %d & off %d, rx buf value  %s \n", len,offset,(char *)value);



    // Return the number of bytes written.
    return len;
}
////////////////////////////////////////////////////////////////
static ssize_t read_str(struct bt_conn *conn, const struct bt_gatt_attr *attr,
          void *buf, uint16_t len, uint16_t offset)
{
	return bt_gatt_attr_read(conn, attr, buf, len, offset, attr->user_data,
				 strlen((char *)attr->user_data));
}


// Callback function to calculate throughput every second

void throughput_timer_callback(TimerHandle_t xTimer)
{
	static uint32_t avg_buff[60]={0};
	static volatile uint32_t throughput_inkbps = 0;
	static volatile uint64_t th_avg=0;
	static uint8_t local_cnt=0;
    // Calculate throughput in bytes per second (bps)
    throughput = frame_count * 513;  // Assuming each frame is 513 bytes
    throughput_inkbps = (throughput * 8) / 1000;
    avg_buff[local_cnt++]=throughput_inkbps;
    if(local_cnt >= 60)
    {
    	for(int i=0;i<60;i++)
    	{
    		th_avg += avg_buff[i];
    	}
    	th_avg /= 60;
    	PRINTF("Average throughput %llu \n",th_avg );
    	local_cnt=0;
    	memset(avg_buff, 0, sizeof(avg_buff));  // Initialize array to 0
    	th_avg = 0;                             // Initialize average to 0
    }

    // Print or log the throughput in kbps
    PRINTF("frames: %d(throughput %ukbps)\n", frame_count,throughput_inkbps );
//    PRINTF(""frames: %d \n"", frame_count);

    // Reset frame count for the next second
    frame_count = 0;
}

// Function to initialize the timer
void init_throughput_timer()
{
    // 1-second software timer
    throughput_timer = xTimerCreate("ThroughputTimer", pdMS_TO_TICKS(1000), pdTRUE, (void *)0, throughput_timer_callback);


    if (throughput_timer != NULL)
    {
        xTimerStart(throughput_timer, 0);
    }
}

void throuput_timer_stop()
{

	xTimerStop(throughput_timer,0);
}


