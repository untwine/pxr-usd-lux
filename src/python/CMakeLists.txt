add_library(pyUsdLux SHARED
    module.cpp
    wrapBoundableLightBase.cpp
    wrapCylinderLight.cpp
    wrapDiskLight.cpp
    wrapDistantLight.cpp
    wrapDomeLight.cpp
    wrapDomeLight_1.cpp
    wrapGeometryLight.cpp
    wrapLightAPI.cpp
    wrapLightFilter.cpp
    wrapLightListAPI.cpp
    wrapListAPI.cpp
    wrapMeshLightAPI.cpp
    wrapNonboundableLightBase.cpp
    wrapPluginLight.cpp
    wrapPluginLightFilter.cpp
    wrapPortalLight.cpp
    wrapRectLight.cpp
    wrapShadowAPI.cpp
    wrapShapingAPI.cpp
    wrapSphereLight.cpp
    wrapTokens.cpp
    wrapVolumeLightAPI.cpp
)

set_target_properties(pyUsdLux
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdLux
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdLux"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdLux"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdLux"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdLux
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdLux
    PUBLIC
        usdLux
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdLux_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdLux_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdLux"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdLux_rpath "${_rpath_prefix}/${_pyUsdLux_libdir_rel}")
    endif()

    set_target_properties(pyUsdLux PROPERTIES INSTALL_RPATH "${_pyUsdLux_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdLux PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdLux PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdLux PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdLux PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdLux
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdLux
        MFB_PACKAGE_NAME=usdLux
        MFB_ALT_PACKAGE_NAME=usdLux
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdLux>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdLux EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdLux
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdLux
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdLux
)
