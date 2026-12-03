if(CONFIG_JOMO_BT_ID_ADDR_OVERRIDE)
  zephyr_library()
  zephyr_library_sources(src/bt_id_addr.c)
endif()
