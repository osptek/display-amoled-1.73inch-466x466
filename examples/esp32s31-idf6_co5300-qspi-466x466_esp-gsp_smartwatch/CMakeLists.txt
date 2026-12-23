# SPDX-License-Identifier: LicenseRef-Espressif-Modified-MIT
cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS "components")
set(SUPPORTED_TARGETS esp32s31)
set(ESP_GSP_EXAMPLE_ASSETS_SUBTREE "scenarios/smartwatch")
set(ESP_GSP_EXAMPLE_ASSETS_SENTINEL "scenes/assets/dial.svg")
set(ESP_GSP_EXAMPLE_ASSETS_FONTS "Ubuntu-L.ttf;Ubuntu-R.ttf")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32s31-idf6_co5300-qspi-466x466_esp-gsp_smartwatch)
