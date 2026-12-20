if (WIN32)
    # Patch CMake's 'add_test' to extend the DLL search path on Windows. Use the
    # target name associated with the test, if it is also a CMake target.

    macro(add_test)
        _add_test(${ARGV})

        cmake_parse_arguments("" "" "NAME" "" ${ARGV})
        if (TARGET ${_NAME})
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:${_NAME}>)
        else()
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:pyUsdLux>)
        endif()
        set(DLL_DIRS
            ${DLL_DIRS}
            "${onetbb_LIB_DIRS_RELEASE}"
            "${onetbb_BIN_DIRS_RELEASE}"
        )
        set_tests_properties(${_NAME}
            PROPERTIES ENVIRONMENT
            "PATH=$<JOIN:$<SHELL_PATH:${DLL_DIRS}>,\;>")
    endmacro()
endif()

# Test scripts are laid out per configuration, mirroring upstream's installed
# 'tests' directory.
set(_testDir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

set(PATH_SEP $<IF:$<BOOL:${WIN32}>,$<SEMICOLON>,:>)

set(_plugins
    "$<TARGET_FILE_DIR:usdLux>/usd/usdLux/resources/plugInfo_$<CONFIG>.json"
    "$<TARGET_FILE_DIR:pxr::sdf>/usd/sdf/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::sdr>/usd/sdr/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usd>/usd/usd/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usdGeom>/usd/usdGeom/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usdShade>/usd/usdShade/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::ar>/usd/ar/resources/plugInfo.json"
)

set(_pythonPath
    "$<TARGET_FILE_DIR:pxr::pyTf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyGf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTrace>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTs>/../.."
    "$<TARGET_FILE_DIR:pxr::pyVt>/../.."
    "$<TARGET_FILE_DIR:pxr::pyWork>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPlug>/../.."
    "$<TARGET_FILE_DIR:pxr::pyAr>/../.."
    "$<TARGET_FILE_DIR:pxr::pyKind>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPcp>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsd>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsdGeom>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdr>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsdShade>/../.."
    "$<TARGET_FILE_DIR:pyUsdLux>/../.."
)

list(JOIN _plugins "${PATH_SEP}" _plugins)
list(JOIN _pythonPath "${PATH_SEP}" _pythonPath)

set(testWrapper
    "${Python_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/testWrapper.py"
    "--env-var=PXR_PLUGINPATH_NAME=${_plugins}"
)

if(BUILD_PYTHON_BINDINGS)
    set(_scripts
        testUsdLuxLight.py
        testUsdLuxLightListAPI.py
        testUsdLuxLinkingAPI.py
    )
    foreach(_script ${_scripts})
        file(GENERATE OUTPUT "${_testDir}/${_script}" INPUT "${_script}")
    endforeach()

    list(APPEND testWrapper
        "--env-var=PYTHONPATH=${_pythonPath}"
    )

    add_test(NAME testUsdLuxLight
        COMMAND ${testWrapper}
            "${_testDir}/testUsdLuxLight.py"
    )

    add_test(NAME testUsdLuxLinkingAPI
        COMMAND ${testWrapper}
            "${_testDir}/testUsdLuxLinkingAPI.py"
            --testenv-dir=testUsdLuxLinkingAPI
    )

    add_test(NAME testUsdLuxLightListAPI
        COMMAND ${testWrapper}
            "${_testDir}/testUsdLuxLightListAPI.py"
            --testenv-dir=testUsdLuxLightListAPI
    )
endif()
