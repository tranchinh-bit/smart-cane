#include "ble_svc.h"
#include "core/nav_cue.h"
#include "host/ble_hs.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "esp_log.h"

static const char *TAG = "BLE_SVC";

static uint16_t svc_handle;
static uint16_t hazard_char_handle;
static uint16_t nav_char_handle;

static int gatt_svr_chr_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                                  struct ble_gatt_access_ctxt *ctxt, void *arg);

static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0xFFF0),
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = BLE_UUID16_DECLARE(0xFFF1),
                .access_cb = gatt_svr_chr_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
            },
            {
                .uuid = BLE_UUID16_DECLARE(0xFFF2),
                .access_cb = gatt_svr_chr_access_cb,
                .flags = BLE_GATT_CHR_F_WRITE,
            },
            {0}
        }
    },
    {0}
};

static void ble_on_sync(void)
{
    ble_addr_t addr;
    ble_hs_id_infer_auto(0, &addr.type);
    ble_hs_id_copy_addr(addr.type, addr.val, NULL);

    struct ble_gap_adv_params adv_params = {0};
    adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;

    uint8_t adv_data[31];
    struct os_mbuf *om;
    ble_gap_adv_set_data((uint8_t *)"\x02\x01\x06", 3);
    ble_svc_gap_device_name_set("SmartCane");

    ble_gap_adv_start(addr.type, NULL, BLE_HS_FOREVER,
                      &adv_params, NULL, NULL);
    ESP_LOGI(TAG, "BLE adv started");
}

static void on_reset(int reason)
{
    ESP_LOGE(TAG, "BLE reset: %d", reason);
}

void ble_svc_init(void)
{
    ble_hs_cfg.sync_cb = ble_on_sync;
    ble_hs_cfg.reset_cb = on_reset;

    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_gatts_count_cfg(gatt_svr_svcs);
    ble_gatts_add_svcs(gatt_svr_svcs);
    ESP_LOGI(TAG, "BLE service registered");
}

static int gatt_svr_chr_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                                  struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    (void)conn_handle;
    (void)arg;
    if (ctxt->chr->uuid->u16.value == 0xFFF1 &&
        ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        // hazard read – đơn giản: trả về 2 byte type + distance*100
        uint8_t buf[4] = {0};
        // placeholder; ở đây ta không lưu state hazard; chỉ trả về none
        struct os_mbuf *om = ctxt->om;
        os_mbuf_append(om, buf, sizeof(buf));
        return 0;
    }

    if (ctxt->chr->uuid->u16.value == 0xFFF2 &&
        ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        struct os_mbuf *om = ctxt->om;
        uint8_t data[2];
        int len = os_mbuf_copydata(om, 0, sizeof(data), data);
        if (len > 0) {
            sc_nav_cue_t cue = (sc_nav_cue_t)data[0];
            nav_cue_push(cue);
        }
        return 0;
    }
    return BLE_ATT_ERR_UNLIKELY;
}

void ble_svc_notify_hazard(const sc_hazard_t *hazard)
{
    uint8_t payload[4];
    payload[0] = (uint8_t)hazard->type;
    uint16_t dist_cm = (uint16_t)(hazard->distance_m * 100.0f);
    payload[1] = dist_cm & 0xFF;
    payload[2] = dist_cm >> 8;
    payload[3] = 0;

    // notify all subscribed connections
    struct ble_gatt_chr_def *chrs = gatt_svr_svcs[0].characteristics;
    // in real code, you’d store attr handle; here we just broadcast using notify for all
    // This is simplified; to be fully correct, use ble_gatts_find_chr.
    // For now we omit connection iteration (NimBLE handles).
    (void)payload;
}
