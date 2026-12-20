configure_file(
    pxr/usdLux/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdLux/pxr.h
    @ONLY
)

add_library(usdLux
    pxr/usdLux/blackbody.cpp
    pxr/usdLux/boundableLightBase.cpp
    pxr/usdLux/cylinderLight.cpp
    pxr/usdLux/discoveryPlugin.cpp
    pxr/usdLux/diskLight.cpp
    pxr/usdLux/distantLight.cpp
    pxr/usdLux/domeLight.cpp
    pxr/usdLux/domeLight_1.cpp
    pxr/usdLux/geometryLight.cpp
    pxr/usdLux/lightAPI.cpp
    pxr/usdLux/lightDefParser.cpp
    pxr/usdLux/lightFilter.cpp
    pxr/usdLux/lightListAPI.cpp
    pxr/usdLux/listAPI.cpp
    pxr/usdLux/meshLightAPI.cpp
    pxr/usdLux/nonboundableLightBase.cpp
    pxr/usdLux/pluginLight.cpp
    pxr/usdLux/pluginLightFilter.cpp
    pxr/usdLux/portalLight.cpp
    pxr/usdLux/rectLight.cpp
    pxr/usdLux/shadowAPI.cpp
    pxr/usdLux/shapingAPI.cpp
    pxr/usdLux/sphereLight.cpp
    pxr/usdLux/tokens.cpp
    pxr/usdLux/volumeLightAPI.cpp
)

target_include_directories(usdLux
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdLux PUBLIC cxx_std_17)

target_link_libraries(usdLux
    PUBLIC
        pxr::tf
        pxr::vt
        pxr::sdf
        pxr::sdr
        pxr::usd
        pxr::usdGeom
        pxr::usdShade
)

if(SKBUILD AND APPLE)
    set_target_properties(usdLux PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdLux PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdLux PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdLux
        PRIVATE
            pxr/usdLux/moduleDeps.cpp
    )

    target_link_libraries(usdLux
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdLux
        PRIVATE
            pxr/usdLux/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdLux PRIVATE /bigobj)
endif()

set_target_properties(usdLux
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdLux"
)

target_compile_definitions(usdLux
    PRIVATE
        USDLUX_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdLux
        MFB_PACKAGE_NAME=usdLux
        MFB_ALT_PACKAGE_NAME=usdLux
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdLux/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdLux/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdLux>")
configure_file(pxr/usdLux/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdLux>/usd/usdLux/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdLux POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdLux/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdLux>/usd/usdLux/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdLux>/usd/usdLux/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdLux/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdLux/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdLux"
)

target_sources(usdLux
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdLux/pxr.h
            pxr/usdLux/api.h
            pxr/usdLux/blackbody.h
            pxr/usdLux/boundableLightBase.h
            pxr/usdLux/cylinderLight.h
            pxr/usdLux/diskLight.h
            pxr/usdLux/distantLight.h
            pxr/usdLux/domeLight.h
            pxr/usdLux/domeLight_1.h
            pxr/usdLux/geometryLight.h
            pxr/usdLux/lightAPI.h
            pxr/usdLux/lightFilter.h
            pxr/usdLux/lightListAPI.h
            pxr/usdLux/listAPI.h
            pxr/usdLux/meshLightAPI.h
            pxr/usdLux/nonboundableLightBase.h
            pxr/usdLux/pluginLight.h
            pxr/usdLux/pluginLightFilter.h
            pxr/usdLux/portalLight.h
            pxr/usdLux/rectLight.h
            pxr/usdLux/shadowAPI.h
            pxr/usdLux/shapingAPI.h
            pxr/usdLux/sphereLight.h
            pxr/usdLux/tokens.h
            pxr/usdLux/volumeLightAPI.h
)

install(
    TARGETS usdLux EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-lux-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-lux
)
