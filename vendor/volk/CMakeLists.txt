set(VOLK_PULL_IN_VULKAN OFF)
set(VOLK_INSTALL OFF)
add_subdirectory(volk)

target_link_libraries(volk PUBLIC Vulkan::Headers)
