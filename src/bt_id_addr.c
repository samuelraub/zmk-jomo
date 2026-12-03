#include <zephyr/init.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(jomo_bt_id_addr, CONFIG_LOG_DEFAULT_LEVEL);

// Must run before zmk_ble_init calls bt_enable(): a preset identity
// supersedes the one stored in flash.
static int jomo_bt_id_addr_init(void) {
    bt_addr_le_t addr;
    int err = bt_addr_le_from_str(CONFIG_JOMO_BT_ID_ADDR, "random", &addr);

    if (err) {
        LOG_ERR("Invalid identity address %s (%d)", CONFIG_JOMO_BT_ID_ADDR, err);
        return 0;
    }

    err = bt_id_create(&addr, NULL);
    if (err < 0) {
        LOG_ERR("Failed to set identity address (%d)", err);
    }

    return 0;
}

SYS_INIT(jomo_bt_id_addr_init, APPLICATION, 0);
