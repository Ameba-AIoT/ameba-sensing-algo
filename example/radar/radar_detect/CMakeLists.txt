ameba_internal_library(example_radar_detect)

target_sources(
    ${CURRENT_LIB_NAME} PRIVATE

    example_radar_detect.c
    app_example.c
)

#scene specific algorithm config example
if(CONFIG_RADAR_M_FRIDGE_SCENE)
    target_sources(${CURRENT_LIB_NAME} PRIVATE example_radar_cfg_m_fridge.c)
else()
    target_sources(${CURRENT_LIB_NAME} PRIVATE example_radar_cfg_general.c)
endif()
