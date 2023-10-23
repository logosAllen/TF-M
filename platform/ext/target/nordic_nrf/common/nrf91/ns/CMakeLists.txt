
target_sources(tfm_ns
     PRIVATE
        gcc/startup_nrf91.c
)

target_sources(platform_ns
    PRIVATE
        ${HAL_NORDIC_PATH}/nrfx/mdk/system_nrf91.c
)

target_include_directories(platform_ns
    PUBLIC
        partition
)
