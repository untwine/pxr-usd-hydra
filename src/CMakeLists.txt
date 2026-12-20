configure_file(
    pxr/usdHydra/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdHydra/pxr.h
    @ONLY
)

add_library(usdHydra
    pxr/usdHydra/discoveryPlugin.cpp
    pxr/usdHydra/generativeProceduralAPI.cpp
    pxr/usdHydra/primAPI.cpp
    pxr/usdHydra/renderPassAPI.cpp
    pxr/usdHydra/tokens.cpp
)

target_include_directories(usdHydra
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdHydra PUBLIC cxx_std_17)

target_link_libraries(usdHydra
    PUBLIC
        pxr::tf
        pxr::usd
        pxr::usdShade
)

if(SKBUILD AND APPLE)
    set_target_properties(usdHydra PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdHydra PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdHydra PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdHydra
        PRIVATE
            pxr/usdHydra/moduleDeps.cpp
    )

    target_link_libraries(usdHydra
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdHydra
        PRIVATE
            pxr/usdHydra/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdHydra PRIVATE /bigobj)
endif()

set_target_properties(usdHydra
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdHydra"
)

target_compile_definitions(usdHydra
    PRIVATE
        USDHYDRA_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdHydra
        MFB_PACKAGE_NAME=usdHydra
        MFB_ALT_PACKAGE_NAME=usdHydra
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdHydra/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdHydra/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdHydra>")
configure_file(pxr/usdHydra/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdHydra>/usd/usdHydra/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdHydra POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdHydra/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdHydra>/usd/usdHydra/resources/generatedSchema.usda"
)

# The discovery plugin finds its shaders in the plugin's resources.
add_custom_command(TARGET usdHydra POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdHydra/shaders"
        "$<TARGET_FILE_DIR:usdHydra>/usd/usdHydra/resources/shaders"
)

install(
    FILES "$<TARGET_FILE_DIR:usdHydra>/usd/usdHydra/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdHydra/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    DIRECTORY pxr/usdHydra/shaders
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdHydra/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdHydra"
)

target_sources(usdHydra
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdHydra/pxr.h
            pxr/usdHydra/api.h
            pxr/usdHydra/discoveryPlugin.h
            pxr/usdHydra/generativeProceduralAPI.h
            pxr/usdHydra/primAPI.h
            pxr/usdHydra/renderPassAPI.h
            pxr/usdHydra/tokens.h
)

install(
    TARGETS usdHydra EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-hydra-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-hydra
)
