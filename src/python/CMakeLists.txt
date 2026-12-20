add_library(pyUsdHydra SHARED
    module.cpp
    wrapGenerativeProceduralAPI.cpp
    wrapPrimAPI.cpp
    wrapRenderPassAPI.cpp
    wrapTokens.cpp
)

set_target_properties(pyUsdHydra
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdHydra
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdHydra"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdHydra"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdHydra"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdHydra
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdHydra
    PUBLIC
        usdHydra
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdHydra_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdHydra_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdHydra"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdHydra_rpath "${_rpath_prefix}/${_pyUsdHydra_libdir_rel}")
    endif()

    set_target_properties(pyUsdHydra PROPERTIES INSTALL_RPATH "${_pyUsdHydra_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdHydra PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdHydra PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdHydra PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdHydra PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdHydra
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdHydra
        MFB_PACKAGE_NAME=usdHydra
        MFB_ALT_PACKAGE_NAME=usdHydra
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdHydra>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdHydra EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdHydra
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdHydra
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdHydra
)
