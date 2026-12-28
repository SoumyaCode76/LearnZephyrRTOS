# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.28.0)

if(BOARD STREQUAL "stm32f429i_disc1")
    set(DTC_OVERLAY_FILE "boards/stm32f429_board.overlay")
    set(CONF_FILE "boards/stm32f429_board.conf")
elseif(BOARD STREQUAL "stm32f4_disco")
    set(DTC_OVERLAY_FILE "boards/stm32f407_board.overlay")
    set(CONF_FILE "boards/stm32f407_board.conf")
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(blinky)

target_sources(app PRIVATE src/main.c src/supporting_functions.c)
