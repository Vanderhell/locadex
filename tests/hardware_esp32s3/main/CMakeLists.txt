set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/test_api_audit.c"
"${ROOT}/tests/test_morton.c"
"${ROOT}/tests/test_voxel.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/locadex_grid_direction8_i32.c"
"${ROOT}/src/locadex_morton3_decode_u32.c"
"${ROOT}/src/locadex_morton3_encode_u32.c"
"${ROOT}/src/locadex_voxel_coords_3d_u32.c"
"${ROOT}/src/locadex_voxel_index_3d_u32.c"
)
idf_component_register(SRCS "runner.c" "hw_trace.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include")
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
set_source_files_properties(${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions" )
set_source_files_properties("${ROOT}/tests/test_api_audit.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/test_morton.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/test_voxel.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
