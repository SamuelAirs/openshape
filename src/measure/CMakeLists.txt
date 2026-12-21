# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

# Measuring real things with the device (docs/MEASURE.md): the screen's true
# scale, a photo straightened onto a known rectangle, a traced stroke fitted
# to lines, arcs and circles, the fold's angle, the level, and the list of
# measurements kept for designing. Pure math, Qt-free: the UI and the
# platform's sensors and camera (src/ui) feed it numbers.
add_library(openshape_measure STATIC
    Fold.cpp Fold.h
    Homography.cpp Homography.h
    Level.cpp Level.h
    Measurement.cpp Measurement.h
    ObjectOutline.cpp ObjectOutline.h
    Outline.cpp Outline.h
    OutlineProfile.cpp OutlineProfile.h
    OutlineSynthetic.cpp OutlineSynthetic.h
    ScreenScale.cpp ScreenScale.h
    StrokeFit.cpp StrokeFit.h
)
# Scan (docs/SCAN.md): photogrammetry from photos of an object standing on a
# sheet of paper: cameras from the paper, masks, carving, multi-view stereo
# (ScanStereo: depth maps fused inside the carved hull), the surface.
target_sources(openshape_measure PRIVATE
    MeshTools.cpp MeshTools.h
    PaperDetect.cpp PaperDetect.h
    Scan.cpp Scan.h
    ScanMask.cpp ScanMask.h
    ScanMath.h
    ScanPose.cpp ScanPose.h
    ScanStereo.cpp ScanStereo.h
    ScanSynthetic.cpp ScanSynthetic.h
    ScanTypes.cpp ScanTypes.h
)
find_package(Threads REQUIRED)
target_link_libraries(openshape_measure PRIVATE Threads::Threads)
target_link_libraries(openshape_measure PUBLIC openshape_core PRIVATE nlohmann_json::nlohmann_json)
target_include_directories(openshape_measure PUBLIC ${PROJECT_SOURCE_DIR}/src)
openshape_set_warnings(openshape_measure)
# ScanStereo.cpp alone, GCC alone: at -O3 (the release preset) GCC 16 reports
# -Warray-bounds inside std::sort on planeCost's `float costs[4]`, and
# warnings are errors there. It is a false alarm: a view gets one pair per
# neighbour and selectNeighbours() keeps at most four neighbours
# (std::clamp(o_.neighbours, 1, 4)), which the compiler cannot see across the
# two functions; a bound written into the loop did not quiet it. Scan is
# parked (docs/SCAN.md: no screen reaches this code), so the one warning is
# turned off for this one file rather than the code reshaped. Every other
# warning stays an error here, and -Warray-bounds stays on everywhere else.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set_source_files_properties(ScanStereo.cpp PROPERTIES COMPILE_OPTIONS "-Wno-array-bounds")
endif()
