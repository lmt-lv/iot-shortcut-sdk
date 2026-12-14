# Copyright 2025 Latvijas Mobilais Telefons
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_BOARD_LMT_SOM_NRF9151_NS)
  set(TFM_PUBLIC_KEY_FORMAT "full")
endif()

if(CONFIG_TFM_FLASH_MERGED_BINARY)
  set_property(TARGET runners_yaml_props_target PROPERTY hex_file tfm_merged.hex)
endif()

board_runner_args(pyocd
  "--target=nrf91"
  "--frequency=4000000"
  "--flash-opt=--connect=under-reset"
  "--dt-flash=n"
)
board_runner_args(jlink "--device=nRF9151_xxCA" "--speed=4000")

# The first runner included is the default for west flash/debug. All runners stay
# available through "west flash -r <runner>".
if(CONFIG_BOARD_LMT_DEVKIT_PYOCD)
  include(${ZEPHYR_BASE}/boards/common/pyocd.board.cmake)
endif()
include(${ZEPHYR_BASE}/boards/common/nrfutil.board.cmake)
include(${ZEPHYR_BASE}/boards/common/nrfjprog.board.cmake)
include(${ZEPHYR_BASE}/boards/common/jlink.board.cmake)
