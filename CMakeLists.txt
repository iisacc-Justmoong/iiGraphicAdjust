cmake_minimum_required(VERSION 3.24)
project(iiGraphicAdjust VERSION 0.6.4 LANGUAGES CXX)
include(./cmake/ModuleImports.cmake)
if(UNIX AND PROJECT_IS_TOP_LEVEL)
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ResourceLinks.cmake")
    iiGraphicAdjust_compat_links("${CMAKE_CURRENT_SOURCE_DIR}/resources" "${CMAKE_CURRENT_BINARY_DIR}")
endif()




set(CMAKE_CXX_EXTENSIONS OFF)

if(PROJECT_IS_TOP_LEVEL AND CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    if(DEFINED ENV{HOME} AND NOT "$ENV{HOME}" STREQUAL "")
        set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/.local/SDK/iiGraphicAdjust" CACHE PATH "Install prefix" FORCE)
    elseif(DEFINED ENV{USERPROFILE} AND NOT "$ENV{USERPROFILE}" STREQUAL "")
        set(CMAKE_INSTALL_PREFIX "$ENV{USERPROFILE}/.local/SDK/iiGraphicAdjust" CACHE PATH "Install prefix" FORCE)
    else()
        message(FATAL_ERROR "Set CMAKE_INSTALL_PREFIX explicitly")
    endif()
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(GenerateExportHeader)
include(CTest)
# A native build may use the SDK's conventional per-user installation.
# Cross builds must supply the target package explicitly through the kit.
set(_adjust_core_hints)
if(NOT CMAKE_CROSSCOMPILING)
    if(DEFINED ENV{HOME} AND NOT "$ENV{HOME}" STREQUAL "")
        list(APPEND _adjust_core_hints "$ENV{HOME}/.local/SDK/iiSDKCore")
    elseif(DEFINED ENV{USERPROFILE} AND NOT "$ENV{USERPROFILE}" STREQUAL "")
        list(APPEND _adjust_core_hints "$ENV{USERPROFILE}/.local/SDK/iiSDKCore")
    endif()
endif()
find_package(iiSDKCore 0.20 CONFIG REQUIRED COMPONENTS Contracts HINTS ${_adjust_core_hints})
option(BUILD_SHARED_LIBS "Build iiGraphicAdjust as a shared library" ON)
if(CMAKE_CROSSCOMPILING)
    set(_adjust_python_default OFF)
else()
    set(_adjust_python_default ON)
endif()
option(IIGRAPHICADJUST_BUILD_PYTHON "Build the native Python editing API" ${_adjust_python_default})

set(_adjust_public_headers
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Advanced/ContentAware.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Advanced/LayerCompositing.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Advanced/Preview.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Objects.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Operation.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/CorrectionExtensions.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/iiGraphicAdjust.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Image.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Raw/RawProcessing.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/PhotoOperations.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/ScannedPhotoSplit.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Masks/LocalCorrections.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/SampleFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Adjustments.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Effects.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Blend.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Mapping.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Hdr.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Tone.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Color.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/DevelopTone.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/DevelopColor.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/DevelopEffects.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Optics.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Masks/Masks.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Development/Develop.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/BlurFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/DistortionFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/UtilityFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/GalleryFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/LightcraftFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/LensFilter.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/PixelFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/RenderFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/MeshFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Raw/CameraRawFilter.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/RetouchFilters.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/DiagnosticFilters.h"
)
foreach(_header IN LISTS _adjust_public_headers)
    get_filename_component(_name "${_header}" NAME)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/include/iiGraphicAdjust/${_name}"
        CONTENT "#pragma once\n#include \"${_header}\"\n")
endforeach()
file(GLOB _adjust_object_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/Core/objects/*.h")
foreach(_header IN LISTS _adjust_object_headers)
    get_filename_component(_name "${_header}" NAME)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/include/iiGraphicAdjust/objects/${_name}"
        CONTENT "#pragma once\n#include \"${_header}\"\n")
endforeach()

add_library(iiGraphicAdjust
    src/Advanced/ContentAware.cpp
    src/Advanced/LayerCompositing.cpp
    src/Advanced/Preview.cpp
    src/Core/Operation.cpp
    src/Core/ObjectCatalog.cpp
    src/Core/OwnedResourceObjects.cpp
    src/Development/DevelopFeatureObjects.cpp
    src/Development/CorrectionExtensions.cpp
    src/Core/Image.cpp
    src/Raw/RawProcessing.cpp
    src/Development/PhotoOperations.cpp
    src/Development/ScannedPhotoSplit.cpp
    src/Filters/SampleFilters.cpp
    src/Development/Adjustments.cpp
    src/Development/Effects.cpp
    src/Development/Mapping.cpp
    src/Development/Hdr.cpp
    src/Development/Tone.cpp
    src/Development/Color.cpp
    src/Development/DevelopTone.cpp
    src/Development/DevelopColor.cpp
    src/Development/DevelopEffects.cpp
    src/Development/Optics.cpp
    src/Masks/Masks.cpp
    src/Masks/LocalCorrections.cpp
    src/Development/Develop.cpp
    src/Filters/BlurFilters.cpp
    src/Filters/DistortionFilters.cpp
    src/Filters/UtilityFilters.cpp
    src/Filters/GalleryFilters.cpp
    src/Filters/LightcraftFilters.cpp
    src/Filters/LensFilter.cpp
    src/Filters/PixelFilters.cpp
    src/Filters/RenderFilters.cpp
    src/Filters/MeshFilters.cpp
    src/Raw/CameraRawFilter.cpp
    src/Filters/RetouchFilters.cpp
    src/Filters/DiagnosticFilters.cpp
    src/Development/Blend.cpp)
add_library(iiGraphicAdjust::iiGraphicAdjust ALIAS iiGraphicAdjust)
target_link_libraries(iiGraphicAdjust PUBLIC iiSDKCore::Contracts)
if(MSVC)
    set_source_files_properties(src/Filters/SampleFilters.cpp PROPERTIES
        COMPILE_OPTIONS /fp:strict)
else()
    set_source_files_properties(src/Filters/SampleFilters.cpp PROPERTIES
        COMPILE_OPTIONS "-fno-fast-math;-ffp-contract=off")
endif()
generate_export_header(iiGraphicAdjust BASE_NAME IIGRAPHICADJUST
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/iiGraphicAdjust/Export.h")
target_compile_features(iiGraphicAdjust PUBLIC cxx_std_23)
target_include_directories(iiGraphicAdjust PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE src/Core src/Development src/Masks src/Filters)
if(NOT BUILD_SHARED_LIBS)
    target_compile_definitions(iiGraphicAdjust PUBLIC IIGRAPHICADJUST_STATIC_DEFINE)
endif()
set_target_properties(iiGraphicAdjust PROPERTIES
    CXX_EXTENSIONS OFF CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN YES
    VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR})
if(MSVC)
    target_compile_options(iiGraphicAdjust PRIVATE /W4 /permissive-)
else()
    target_compile_options(iiGraphicAdjust PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(IIGRAPHICADJUST_BUILD_PYTHON)
    find_package(Python3 REQUIRED COMPONENTS Interpreter Development.Module)
    set_target_properties(iiGraphicAdjust PROPERTIES POSITION_INDEPENDENT_CODE ON)
    Python3_add_library(_iigraphicadjust MODULE WITH_SOABI
        src/Python/AdvancedPython.cpp
        src/Python/ContentPython.cpp
        src/Python/LayerPython.cpp
        src/Python/RadialBlurPython.cpp
        src/Python/GeometryPython.cpp
        src/Python/ScannedPhotoPython.cpp
        src/Python/GalleryAPython.cpp
        src/Python/GalleryBPython.cpp
        src/Python/GalleryCPython.cpp
        src/Python/PreviewPython.cpp)
    target_compile_features(_iigraphicadjust PRIVATE cxx_std_23)
    target_include_directories(_iigraphicadjust PRIVATE third_party/pybind11/include)
    target_link_libraries(_iigraphicadjust PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    if(MSVC)
        target_compile_options(_iigraphicadjust PRIVATE /O1)
    else()
        target_compile_options(_iigraphicadjust PRIVATE -O1)
    endif()
    if(APPLE)
        set_target_properties(_iigraphicadjust PROPERTIES INSTALL_RPATH "@loader_path/../..")
    elseif(UNIX)
        set_target_properties(_iigraphicadjust PROPERTIES INSTALL_RPATH "$ORIGIN/../..")
    endif()
    if(WIN32)
        set(_adjust_python_install_dir "${CMAKE_INSTALL_BINDIR}/iiGraphicAdjust/python")
    else()
        set(_adjust_python_install_dir "${CMAKE_INSTALL_LIBDIR}/iiGraphicAdjust/python")
    endif()
    install(TARGETS _iigraphicadjust LIBRARY DESTINATION "${_adjust_python_install_dir}"
        RUNTIME DESTINATION "${_adjust_python_install_dir}")
    install(FILES src/Python/iigraphicadjust.py DESTINATION "${_adjust_python_install_dir}")
endif()

set(_package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/iiGraphicAdjust")
install(TARGETS iiGraphicAdjust EXPORT iiGraphicAdjustTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES ${_adjust_public_headers}
    "${CMAKE_CURRENT_BINARY_DIR}/include/iiGraphicAdjust/Export.h"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/iiGraphicAdjust)
install(DIRECTORY src/Core/objects
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/iiGraphicAdjust
    FILES_MATCHING PATTERN "*.h")
install(EXPORT iiGraphicAdjustTargets NAMESPACE iiGraphicAdjust:: DESTINATION "${_package_dir}")
configure_package_config_file(cmake/iiGraphicAdjustConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/iiGraphicAdjustConfig.cmake" INSTALL_DESTINATION "${_package_dir}")
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/iiGraphicAdjustConfigVersion.cmake"
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/iiGraphicAdjustConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/iiGraphicAdjustConfigVersion.cmake" DESTINATION "${_package_dir}")
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/iiGraphicAdjust)
install(FILES third_party/photocraft/LICENSE-MIT DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/iiGraphicAdjust/photocraft)
install(FILES third_party/lightcraft/LICENSE-MIT DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/iiGraphicAdjust/lightcraft)
install(FILES third_party/pybind11/LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/iiGraphicAdjust/pybind11)
install(FILES README.md DESTINATION ${CMAKE_INSTALL_DATADIR}/iiGraphicAdjust)
install(DIRECTORY docs/ DESTINATION ${CMAKE_INSTALL_DATADIR}/iiGraphicAdjust/docs)
install(DIRECTORY third_party/ DESTINATION ${CMAKE_INSTALL_DATADIR}/iiGraphicAdjust/third_party)

if(BUILD_TESTING)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_executable(iiGraphicAdjustDefringeTests tests/layer_defringe.cpp)
    target_link_libraries(iiGraphicAdjustDefringeTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.layer_defringe COMMAND iiGraphicAdjustDefringeTests)
    add_executable(iiGraphicAdjustEqualizeSelectionTests tests/equalize_selection.cpp)
    target_link_libraries(iiGraphicAdjustEqualizeSelectionTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.equalize_selection COMMAND iiGraphicAdjustEqualizeSelectionTests)
    add_executable(iiGraphicAdjustMatchColorSelectionTests tests/match_color_selection.cpp)
    target_link_libraries(iiGraphicAdjustMatchColorSelectionTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.match_color_selection COMMAND iiGraphicAdjustMatchColorSelectionTests)
    add_executable(iiGraphicAdjustScannedPhotoSplitTests tests/scanned_photo_split.cpp)
    target_link_libraries(iiGraphicAdjustScannedPhotoSplitTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.scanned_photo_split COMMAND iiGraphicAdjustScannedPhotoSplitTests)
    set(_adjust_python_installed_check)
    if(IIGRAPHICADJUST_BUILD_PYTHON)
        list(APPEND _adjust_python_installed_check --python "${Python3_EXECUTABLE}"
            --python-dir "${_adjust_python_install_dir}")
    endif()
    add_executable(iiGraphicAdjustAdvancedEditingTests tests/advanced_editing.cpp)
    target_link_libraries(iiGraphicAdjustAdvancedEditingTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case content layers previews)
        add_test(NAME iiGraphicAdjust.advanced.${_case} COMMAND iiGraphicAdjustAdvancedEditingTests ${_case})
        set_tests_properties(iiGraphicAdjust.advanced.${_case} PROPERTIES TIMEOUT 120)
    endforeach()
    add_test(NAME iiGraphicAdjust.advanced.documentation
        COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tools/sync_editing_docs.py" --check)
    if(IIGRAPHICADJUST_BUILD_PYTHON)
        add_test(NAME iiGraphicAdjust.scanned_photo_split_python
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/scanned_photo_split_python.py"
                "$<TARGET_FILE_DIR:_iigraphicadjust>" "${CMAKE_CURRENT_SOURCE_DIR}/src/Python")
        add_test(NAME iiGraphicAdjust.equalize_selection_python
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/equalize_selection_python.py"
                "$<TARGET_FILE_DIR:_iigraphicadjust>" "${CMAKE_CURRENT_SOURCE_DIR}/src/Python")
        add_test(NAME iiGraphicAdjust.match_color_selection_python
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/match_color_selection_python.py"
                "$<TARGET_FILE_DIR:_iigraphicadjust>" "${CMAKE_CURRENT_SOURCE_DIR}/src/Python")
        add_test(NAME iiGraphicAdjust.radial_blur_python
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/radial_blur_python.py"
                "$<TARGET_FILE_DIR:_iigraphicadjust>" "${CMAKE_CURRENT_SOURCE_DIR}/src/Python")
        add_test(NAME iiGraphicAdjust.advanced.python
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/advanced_python.py"
                "$<TARGET_FILE_DIR:_iigraphicadjust>" "${CMAKE_CURRENT_SOURCE_DIR}/src/Python")
        add_test(NAME iiGraphicAdjust.advanced.python_bindings_current
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_gallery_python.py" --check)
    endif()
    set(_graphic_test_runner "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/resource_runner.py" auto
        "${CMAKE_CURRENT_SOURCE_DIR}/resources")
    add_test(NAME iiGraphicAdjust.resource_workspace COMMAND ${_graphic_test_runner}
        "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_resource_runner.py")
    add_test(NAME iiGraphicAdjust.package_isolation COMMAND ${_graphic_test_runner}
        "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_installed_checks.py")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources/dependencies/references/photocraft/.git" AND
       EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources/dependencies/references/lightcraft/.git")
        add_test(NAME iiGraphicAdjust.reference_audit COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/audit_filter_coverage.py" --references)
    endif()
    if(UNIX)
        add_test(NAME iiGraphicAdjust.resource_links COMMAND ${_graphic_test_runner}
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_resource_links.py"
            "${CMAKE_COMMAND}" @WORK@)
    endif()
    add_test(NAME iiGraphicAdjust.install_licenses COMMAND ${_graphic_test_runner} "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/installed_checks.py" --mode licenses
        --source "${CMAKE_CURRENT_SOURCE_DIR}" --build "${CMAKE_CURRENT_BINARY_DIR}"
        --workspace @WORK@ --cmake "${CMAKE_COMMAND}" --config "$<CONFIG>")
    set_tests_properties(iiGraphicAdjust.install_licenses PROPERTIES TIMEOUT 180)
    add_test(NAME iiGraphicAdjust.source_layout COMMAND ${CMAKE_COMMAND}
        "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/source_layout.cmake")
    add_test(NAME iiGraphicAdjust.sdk_boundary
        COMMAND ${CMAKE_COMMAND} "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/sdk_boundary.cmake")
    add_test(NAME iiGraphicAdjust.objects.installed_package
        COMMAND ${_graphic_test_runner} "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/installed_checks.py" --mode consumer
            --source "${CMAKE_CURRENT_SOURCE_DIR}" --build "${CMAKE_CURRENT_BINARY_DIR}"
            --workspace @WORK@ --cmake "${CMAKE_COMMAND}" --config "$<CONFIG>"
            --compiler "${CMAKE_CXX_COMPILER}" "--cxx-flags=${CMAKE_CXX_FLAGS}"
            --core-dir "${iiSDKCore_DIR}"
            ${_adjust_python_installed_check}
            --ctest "${CMAKE_CTEST_COMMAND}")
    set_tests_properties(iiGraphicAdjust.objects.installed_package PROPERTIES TIMEOUT 240)
    add_test(NAME iiGraphicAdjust.objects.installed_build
        COMMAND ${_graphic_test_runner} "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/installed_checks.py" --mode consumer-build
            --source "${CMAKE_CURRENT_SOURCE_DIR}" --build "${CMAKE_CURRENT_BINARY_DIR}"
            --workspace @WORK@ --cmake "${CMAKE_COMMAND}" --config "$<CONFIG>"
            --compiler "${CMAKE_CXX_COMPILER}" "--cxx-flags=${CMAKE_CXX_FLAGS}"
            --core-dir "${iiSDKCore_DIR}")
    set_tests_properties(iiGraphicAdjust.objects.installed_build PROPERTIES TIMEOUT 240)
    add_executable(iiGraphicAdjustObjectCatalogTests tests/object_catalog_execution.cpp)
    target_link_libraries(iiGraphicAdjustObjectCatalogTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case adjustment analysis blur cameraRaw color composite correction develop diagnostic distortion
            effects gallery geometry hdr local look mapping mask optics pixel raw render resource retouch sample tone utility)
        add_test(NAME iiGraphicAdjust.objects.execute.${_case} COMMAND iiGraphicAdjustObjectCatalogTests ${_case})
        set_tests_properties(iiGraphicAdjust.objects.execute.${_case} PROPERTIES TIMEOUT 120)
    endforeach()
    add_executable(iiGraphicAdjustCorrectionExtensionsTests tests/correction_extensions.cpp)
    target_link_libraries(iiGraphicAdjustCorrectionExtensionsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case alpha flat fills detail analysis validation)
        add_test(NAME iiGraphicAdjust.extensions.${_case} COMMAND iiGraphicAdjustCorrectionExtensionsTests ${_case})
        set_tests_properties(iiGraphicAdjust.extensions.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustOperationObjectsTests tests/operation_objects.cpp)
    target_link_libraries(iiGraphicAdjustOperationObjectsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case ordering ownership masking failures catalog)
        add_test(NAME iiGraphicAdjust.objects.${_case} COMMAND iiGraphicAdjustOperationObjectsTests ${_case})
        set_tests_properties(iiGraphicAdjust.objects.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustLocalCorrectionsTests tests/local_corrections.cpp)
    target_link_libraries(iiGraphicAdjustLocalCorrectionsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case identity coverage spaces alpha validation composition)
        add_test(NAME iiGraphicAdjust.localCorrection.${_case} COMMAND iiGraphicAdjustLocalCorrectionsTests ${_case})
        set_tests_properties(iiGraphicAdjust.localCorrection.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustSampleFiltersTests tests/sample_filters.cpp)
    target_link_libraries(iiGraphicAdjustSampleFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case average8 average16 float selection fill solarize validation)
        add_test(NAME iiGraphicAdjust.sample.${_case} COMMAND iiGraphicAdjustSampleFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.sample.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustRawTests tests/raw_processing.cpp)
    target_link_libraries(iiGraphicAdjustRawTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case patterns interpolation calibration rendering layout validation)
        add_test(NAME iiGraphicAdjust.raw.${_case} COMMAND iiGraphicAdjustRawTests ${_case})
        set_tests_properties(iiGraphicAdjust.raw.${_case} PROPERTIES TIMEOUT 30)
    endforeach()
    add_executable(iiGraphicAdjustPhotoTests tests/photo_operations.cpp)
    target_link_libraries(iiGraphicAdjustPhotoTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case orientation crop histogram validation)
        add_test(NAME iiGraphicAdjust.photo.${_case} COMMAND iiGraphicAdjustPhotoTests ${_case})
        set_tests_properties(iiGraphicAdjust.photo.${_case} PROPERTIES TIMEOUT 30)
    endforeach()
    add_executable(iiGraphicAdjustDiagnosticFiltersTests tests/diagnostic_filters.cpp)
    target_link_libraries(iiGraphicAdjustDiagnosticFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case point masks gamut validation)
        add_test(NAME iiGraphicAdjust.diagnostic.${_case} COMMAND iiGraphicAdjustDiagnosticFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.diagnostic.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustRetouchFiltersTests tests/retouch_filters.cpp)
    target_link_libraries(iiGraphicAdjustRetouchFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case spots eyes dust validation)
        add_test(NAME iiGraphicAdjust.retouch.${_case} COMMAND iiGraphicAdjustRetouchFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.retouch.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustMeshFiltersTests tests/mesh_filters.cpp)
    target_link_libraries(iiGraphicAdjustMeshFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case liquify wide puppet perspective vanishing validation)
        add_test(NAME iiGraphicAdjust.mesh.${_case} COMMAND iiGraphicAdjustMeshFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.mesh.${_case} PROPERTIES TIMEOUT 180)
    endforeach()
    add_executable(iiGraphicAdjustCameraRawFilterTests tests/camera_raw_filter.cpp)
    target_link_libraries(iiGraphicAdjustCameraRawFilterTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case oracle basic color detail effects validation invariants)
        add_test(NAME iiGraphicAdjust.cameraRaw.${_case} COMMAND iiGraphicAdjustCameraRawFilterTests ${_case})
        set_tests_properties(iiGraphicAdjust.cameraRaw.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustLensFilterTests tests/lens_filter.cpp)
    target_link_libraries(iiGraphicAdjustLensFilterTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.filters.lens COMMAND iiGraphicAdjustLensFilterTests)
    set_tests_properties(iiGraphicAdjust.filters.lens PROPERTIES TIMEOUT 60)
    add_executable(iiGraphicAdjustGalleryFiltersTests tests/gallery_filters.cpp)
    target_link_libraries(iiGraphicAdjustGalleryFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case coloredPencil cutout dryBrush galleryFilmGrain fresco neonGlow paintDaubs paletteKnife
            plasticWrap posterEdges roughPastels smudgeStick sponge underpainting watercolor accentedEdges
            angledStrokes crosshatch darkStrokes inkOutlines spatter sprayedStrokes sumiE diffuseGlow glass
            oceanRipple basRelief chalkCharcoal charcoal chrome conteCrayon graphicPen halftonePattern
            notePaper photocopy plaster reticulation stamp tornEdges waterPaper glowingEdges craquelure
            grain mosaicTiles patchwork stainedGlass texturizer oracles stack)
        add_test(NAME iiGraphicAdjust.gallery.${_case} COMMAND iiGraphicAdjustGalleryFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.gallery.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustLightcraftFiltersTests tests/lightcraft_filters.cpp)
    target_link_libraries(iiGraphicAdjustLightcraftFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case looks presets resize invalid)
        add_test(NAME iiGraphicAdjust.lightcraft.${_case} COMMAND iiGraphicAdjustLightcraftFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.lightcraft.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustPixelFiltersTests tests/pixel_filters.cpp)
    target_link_libraries(iiGraphicAdjustPixelFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case pixelate stylize validation)
        add_test(NAME iiGraphicAdjust.pixel.${_case} COMMAND iiGraphicAdjustPixelFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.pixel.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustRenderFiltersTests tests/render_filters.cpp)
    target_link_libraries(iiGraphicAdjustRenderFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case noise light procedural validation)
        add_test(NAME iiGraphicAdjust.render.${_case} COMMAND iiGraphicAdjustRenderFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.render.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustCoreFiltersTests tests/core_filters.cpp)
    target_link_libraries(iiGraphicAdjustCoreFiltersTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case blur distortion utility isolation validation)
        add_test(NAME iiGraphicAdjust.filters.${_case} COMMAND iiGraphicAdjustCoreFiltersTests ${_case})
        set_tests_properties(iiGraphicAdjust.filters.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustMasksInvariantsTests tests/masks_invariants.cpp)
    target_link_libraries(iiGraphicAdjustMasksInvariantsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.develop.mask-invariants COMMAND iiGraphicAdjustMasksInvariantsTests)
    set_tests_properties(iiGraphicAdjust.develop.mask-invariants PROPERTIES TIMEOUT 60)
    add_executable(iiGraphicAdjustMasksTests tests/masks.cpp)
    target_link_libraries(iiGraphicAdjustMasksTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case shapes combine local pipeline)
        add_test(NAME iiGraphicAdjust.develop.${_case} COMMAND iiGraphicAdjustMasksTests ${_case})
        set_tests_properties(iiGraphicAdjust.develop.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustDevelopInvariantsTests tests/develop_invariants.cpp)
    target_link_libraries(iiGraphicAdjustDevelopInvariantsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case oracle invariants validation)
        add_test(NAME iiGraphicAdjust.develop.${_case} COMMAND iiGraphicAdjustDevelopInvariantsTests ${_case})
        set_tests_properties(iiGraphicAdjust.develop.${_case} PROPERTIES TIMEOUT 60)
    endforeach()
    add_executable(iiGraphicAdjustOpticsTests tests/optics.cpp)
    target_link_libraries(iiGraphicAdjustOpticsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.develop.optics COMMAND iiGraphicAdjustOpticsTests)
    set_tests_properties(iiGraphicAdjust.develop.optics PROPERTIES TIMEOUT 30)
    add_executable(iiGraphicAdjustDevelopEffectsTests tests/develop_effects.cpp)
    target_link_libraries(iiGraphicAdjustDevelopEffectsTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case effects vignette grain detail)
        add_test(NAME iiGraphicAdjust.develop.${_case} COMMAND iiGraphicAdjustDevelopEffectsTests ${_case})
        set_tests_properties(iiGraphicAdjust.develop.${_case} PROPERTIES TIMEOUT 30)
    endforeach()
    add_executable(iiGraphicAdjustDevelopColorTests tests/develop_color.cpp)
    target_link_libraries(iiGraphicAdjustDevelopColorTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case mixer point grading calibration)
        add_test(NAME iiGraphicAdjust.develop.${_case} COMMAND iiGraphicAdjustDevelopColorTests ${_case})
        set_tests_properties(iiGraphicAdjust.develop.${_case} PROPERTIES TIMEOUT 30)
    endforeach()
    add_executable(iiGraphicAdjustDevelopToneTests tests/develop_tone.cpp)
    target_link_libraries(iiGraphicAdjustDevelopToneTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case wb light curve)
        add_test(NAME iiGraphicAdjust.develop.${_case} COMMAND iiGraphicAdjustDevelopToneTests ${_case})
        set_tests_properties(iiGraphicAdjust.develop.${_case} PROPERTIES TIMEOUT 30)
    endforeach()
    add_executable(iiGraphicAdjustTests tests/processing.cpp)
    target_link_libraries(iiGraphicAdjustTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    set_target_properties(iiGraphicAdjustTests PROPERTIES CXX_EXTENSIONS OFF)
    foreach(_case validation conversion adjustment blend blur sharpen noise invariants)
        add_test(NAME iiGraphicAdjust.${_case} COMMAND iiGraphicAdjustTests ${_case})
        set_tests_properties(iiGraphicAdjust.${_case} PROPERTIES TIMEOUT 20)
    endforeach()
    add_executable(iiGraphicAdjustMappingTests tests/mapping.cpp)
    target_link_libraries(iiGraphicAdjustMappingTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case gradient lookup parser)
        add_test(NAME iiGraphicAdjust.mapping.${_case} COMMAND iiGraphicAdjustMappingTests ${_case})
    endforeach()
    add_executable(iiGraphicAdjustHdrTests tests/hdr.cpp)
    target_link_libraries(iiGraphicAdjustHdrTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    add_test(NAME iiGraphicAdjust.hdr COMMAND iiGraphicAdjustHdrTests)
    add_executable(iiGraphicAdjustToneTests tests/tone.cpp)
    target_link_libraries(iiGraphicAdjustToneTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case brightness levels curves exposure shadows discrete histogram automatic validation invariants)
        add_test(NAME iiGraphicAdjust.tone.${_case} COMMAND iiGraphicAdjustToneTests ${_case})
        set_tests_properties(iiGraphicAdjust.tone.${_case} PROPERTIES TIMEOUT 20)
    endforeach()
    add_executable(iiGraphicAdjustColorTests tests/color.cpp)
    target_link_libraries(iiGraphicAdjustColorTests PRIVATE iiGraphicAdjust::iiGraphicAdjust)
    foreach(_case hue vibrance balance black-white filter mixer selective replace match validation invariants)
        add_test(NAME iiGraphicAdjust.color.${_case} COMMAND iiGraphicAdjustColorTests ${_case})
        set_tests_properties(iiGraphicAdjust.color.${_case} PROPERTIES TIMEOUT 20)
    endforeach()
    set_target_properties(iiGraphicAdjustMappingTests iiGraphicAdjustHdrTests
        iiGraphicAdjustToneTests iiGraphicAdjustColorTests PROPERTIES CXX_EXTENSIONS OFF)
    set_tests_properties(iiGraphicAdjust.mapping.gradient iiGraphicAdjust.mapping.lookup
        iiGraphicAdjust.mapping.parser iiGraphicAdjust.hdr PROPERTIES TIMEOUT 20)
endif()
