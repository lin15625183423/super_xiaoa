# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

# ESP-IDF project configuration
set(EXTRA_COMPONENT_DIRS "components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(super_xiaoa)

# SPIFFS 分区镜像（先运行: python tools/mk_spiffs_assets.py）
spiffs_create_partition_image(spiffs spiffs FLASH_IN_PROJECT)
