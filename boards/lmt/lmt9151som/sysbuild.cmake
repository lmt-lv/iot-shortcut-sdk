if(TARGET b0)
  add_overlay_dts(b0 ${CMAKE_CURRENT_LIST_DIR}/b0.overlay)
endif()

get_property(ALL_IMAGES GLOBAL PROPERTY sysbuild_images)   # every image of this build

if(SB_CONFIG_MERGED_HEX_FILES)
  add_custom_target(post_build ALL
    COMMAND ${WEST} ncs-mergehex ${CMAKE_CURRENT_LIST_DIR}/mergehex.yaml --no-rebuild --build-dir ${CMAKE_BINARY_DIR}
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running west ncs-mergehex"
    USES_TERMINAL
  )
  add_dependencies(post_build
    ${ALL_IMAGES}
    merged_lmt9151som_nrf9151_target
    merged_lmt9151som_nrf9151_ns_target
  )
endif()

# Select the default west runner of every image (see board.cmake). The value is always
# written, also when disabled: an image keeps its previous .config value for a symbol
# that sysbuild simply stops setting.
foreach(image ${ALL_IMAGES})
  set_config_bool(${image} CONFIG_BOARD_LMT_DEVKIT_PYOCD "${SB_CONFIG_LMT_DEVKIT_PYOCD}")
endforeach()

# Flash targets used by .vscode/tasks.json. Both program merged.hex in one go;
# SB_CONFIG_LMT_DEVKIT_PYOCD (sysbuild.conf) selects between pyOCD (DAPLink) and the
# default west runner (nrfutil with a J-Link).
if(SB_CONFIG_MERGED_HEX_FILES)
  if(SB_CONFIG_LMT_DEVKIT_PYOCD)
    set(SOM_FLASH_CMD pyocd flash --target nrf91 --frequency 4000000 ${CMAKE_BINARY_DIR}/merged.hex)
    # Mass erase also clears UICR (NSIB key hashes), which "pyocd flash -e chip" does not.
    set(SOM_ERASE_FLASH_CMD pyocd erase --mass --target nrf91 COMMAND ${SOM_FLASH_CMD})

  else()
    # Only the main image's runner is used, with its hex file replaced by the merged one.
    set(SOM_WEST_FLASH ${WEST} flash --no-rebuild --build-dir ${CMAKE_BINARY_DIR}
      --domain ${DEFAULT_IMAGE} --hex-file)
    set(SOM_FLASH_CMD ${SOM_WEST_FLASH} ${CMAKE_BINARY_DIR}/merged.hex)
    set(SOM_ERASE_FLASH_CMD ${SOM_WEST_FLASH} ${CMAKE_BINARY_DIR}/merged.hex --erase)

  endif()
  set(SOM_FLASH_DEPENDS post_build)

elseif(SB_CONFIG_LMT_DEVKIT_PYOCD)
  message(FATAL_ERROR "SB_CONFIG_LMT_DEVKIT_PYOCD requires SB_CONFIG_MERGED_HEX_FILES=y")

else()
  set(SOM_FLASH_CMD ${WEST} flash --no-rebuild --build-dir ${CMAKE_BINARY_DIR})
  set(SOM_ERASE_FLASH_CMD ${SOM_FLASH_CMD} --erase)
  set(SOM_FLASH_DEPENDS ${ALL_IMAGES})

endif()

add_custom_target(som_flash
  COMMAND ${SOM_FLASH_CMD}
  DEPENDS ${SOM_FLASH_DEPENDS}
  USES_TERMINAL
)
add_custom_target(som_erase_flash
  COMMAND ${SOM_ERASE_FLASH_CMD}
  DEPENDS ${SOM_FLASH_DEPENDS}
  USES_TERMINAL
)
