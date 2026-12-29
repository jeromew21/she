cmake_minimum_required(VERSION 3.16)
project(she C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
endif()

if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR
        "Bootstrapping she requires Clang to compile bootstrap/shec.ll. "
        "Re-configure with -DCMAKE_C_COMPILER=clang (e.g. Ninja + LLVM) or -T ClangCL (Visual Studio).")
endif()

# Place built libraries alongside executables so shec finds she_runtime automatically.
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

add_library(she_runtime STATIC runtime/she_runtime.c)
target_include_directories(she_runtime PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/runtime")
set_target_properties(she_runtime PROPERTIES OUTPUT_NAME "she_runtime")

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(she_runtime PRIVATE -O2 -Wall -Wextra)
endif()

set(SHE_SYS_LIBS "")
if(WIN32)
    list(APPEND SHE_SYS_LIBS -lws2_32 -Wl,/STACK:8388608)
elseif(UNIX AND NOT APPLE)
    list(APPEND SHE_SYS_LIBS -lpthread -lm)
endif()

set(SHEC_BOOT_EXE "${CMAKE_CURRENT_BINARY_DIR}/shec_boot${CMAKE_EXECUTABLE_SUFFIX}")
set(SHEC_EXE "${CMAKE_CURRENT_BINARY_DIR}/shec${CMAKE_EXECUTABLE_SUFFIX}")
set(SHE_LSP_EXE "${CMAKE_CURRENT_BINARY_DIR}/she-lsp${CMAKE_EXECUTABLE_SUFFIX}")

file(GLOB SHE_SELFHOST_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/*.she")
file(GLOB SHE_STD_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/std/*.she" "${CMAKE_CURRENT_SOURCE_DIR}/std/she_raylib.c")
file(GLOB SHE_LSP_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lsp/*.she" "${CMAKE_CURRENT_SOURCE_DIR}/lsp/*.c")

option(SHE_MUSL "Build static Linux binaries with musl-gcc" OFF)
set(SHE_STAGE2_FLAGS "")
if(SHE_MUSL)
    find_program(SHE_CLANG_BIN clang REQUIRED)
    set(SHE_STAGE2_FLAGS "--static")
endif()

# Stage 1: compile bootstrap/shec.ll + she_runtime -> shec_boot
if(SHE_MUSL)
    set(SHEC_BOOT_OBJ "${CMAKE_CURRENT_BINARY_DIR}/shec_boot.o")
    add_custom_command(
        OUTPUT "${SHEC_BOOT_EXE}"
        COMMAND "${SHE_CLANG_BIN}" -c -O2 -Wno-override-module
            "${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/shec.ll"
            -o "${SHEC_BOOT_OBJ}"
        COMMAND "${CMAKE_C_COMPILER}" -O2 -static
            "${SHEC_BOOT_OBJ}"
            "$<TARGET_FILE:she_runtime>"
            -o "${SHEC_BOOT_EXE}"
            ${SHE_SYS_LIBS}
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/shec.ll" she_runtime
        COMMENT "Linking bootstrap compiler (shec_boot, musl static)"
        VERBATIM
    )
else()
    add_custom_command(
        OUTPUT "${SHEC_BOOT_EXE}"
        COMMAND "${CMAKE_C_COMPILER}" -O2 -Wno-override-module
            "${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/shec.ll"
            "$<TARGET_FILE:she_runtime>"
            -o "${SHEC_BOOT_EXE}"
            ${SHE_SYS_LIBS}
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/shec.ll" she_runtime
        COMMENT "Linking bootstrap compiler (shec_boot)"
        VERBATIM
    )
endif()

set(SHE_CC_ENV "${CMAKE_C_COMPILER}")
set(SHE_STAGE2_OPT "")
if(WIN32)
    get_filename_component(SHE_CC_ENV "${CMAKE_C_COMPILER}" NAME)
    # Stage-0 bootstrap/shec.ll enables ThinLTO at -O2/-O3 when CC contains "clang",
    # which fails with MSVC link.exe on Windows; use -O1 for Stage-1 bootstrap.
    set(SHE_STAGE2_OPT "-O1")
endif()

# Stage 2: self-host compile selfhost/shec.she -> shec
if(SHE_MUSL)
    set(SHEC_STAGE2_LL "${CMAKE_CURRENT_BINARY_DIR}/shec_stage2.ll")
    set(SHEC_STAGE2_OBJ "${CMAKE_CURRENT_BINARY_DIR}/shec_stage2.o")
    add_custom_command(
        OUTPUT "${SHEC_EXE}"
        COMMAND "${SHEC_BOOT_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${CMAKE_CURRENT_BINARY_DIR}/shec_stage2" --emit-ll
        COMMAND "${SHE_CLANG_BIN}" -c -O2 -Wno-override-module "${SHEC_STAGE2_LL}" -o "${SHEC_STAGE2_OBJ}"
        COMMAND "${CMAKE_C_COMPILER}" -O2 -static "${SHEC_STAGE2_OBJ}" "$<TARGET_FILE:she_runtime>" -o "${SHEC_EXE}" ${SHE_SYS_LIBS}
        COMMAND "${CMAKE_COMMAND}" -E rm -f "${SHEC_STAGE2_LL}" "${SHEC_STAGE2_OBJ}"
        DEPENDS "${SHEC_BOOT_EXE}" ${SHE_SELFHOST_SRCS} ${SHE_STD_SRCS}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Building self-hosted compiler (shec, musl static)"
        VERBATIM
    )
else()
    add_custom_command(
        OUTPUT "${SHEC_EXE}"
        COMMAND "${CMAKE_COMMAND}" -E env "CC=${SHE_CC_ENV}"
            "${SHEC_BOOT_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${SHEC_EXE}" ${SHE_STAGE2_OPT}
        DEPENDS "${SHEC_BOOT_EXE}" ${SHE_SELFHOST_SRCS} ${SHE_STD_SRCS}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Building self-hosted compiler (shec)"
        VERBATIM
    )
endif()

add_custom_target(shec_bin ALL DEPENDS "${SHEC_EXE}")

# Language server: she-lsp
set(SHE_LSP_IO_OBJ "${CMAKE_CURRENT_BINARY_DIR}/lsp_io.o")
add_custom_command(
    OUTPUT "${SHE_LSP_IO_OBJ}"
    COMMAND "${CMAKE_C_COMPILER}" -c -O2 -I"${CMAKE_CURRENT_SOURCE_DIR}/runtime"
        "${CMAKE_CURRENT_SOURCE_DIR}/lsp/lsp_io.c" -o "${SHE_LSP_IO_OBJ}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lsp/lsp_io.c"
    COMMENT "Compiling LSP I/O runtime (lsp_io.o)"
    VERBATIM
)

add_custom_command(
    OUTPUT "${SHE_LSP_EXE}"
    COMMAND "${CMAKE_COMMAND}" -E env "CC=${SHE_CC_ENV}"
        "${SHEC_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/lsp/she_lsp.she" -o "${SHE_LSP_EXE}" "${SHE_LSP_IO_OBJ}" ${SHE_STAGE2_FLAGS}
    DEPENDS "${SHEC_EXE}" "${SHE_LSP_IO_OBJ}" ${SHE_LSP_SRCS} ${SHE_STD_SRCS}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Building she-lsp"
    VERBATIM
)

add_custom_target(she_lsp_bin ALL DEPENDS "${SHE_LSP_EXE}")

# Bootstrap fixed-point verification (Stage 2 == Stage 3)
set(SHEC_S2_EXE "${CMAKE_CURRENT_BINARY_DIR}/shec_s2${CMAKE_EXECUTABLE_SUFFIX}")
set(SHEC_S2_LL "${CMAKE_CURRENT_BINARY_DIR}/shec_s2.ll")
set(SHEC_S3_LL "${CMAKE_CURRENT_BINARY_DIR}/shec_s3.ll")

if(SHE_MUSL)
    set(SHEC_S2_OBJ "${CMAKE_CURRENT_BINARY_DIR}/shec_s2.o")
    add_custom_target(bootstrap
        COMMAND "${SHEC_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${CMAKE_CURRENT_BINARY_DIR}/shec_s2" --emit-ll
        COMMAND "${SHE_CLANG_BIN}" -c -O0 -Wno-override-module "${SHEC_S2_LL}" -o "${SHEC_S2_OBJ}"
        COMMAND "${CMAKE_C_COMPILER}" -O0 -static "${SHEC_S2_OBJ}" "$<TARGET_FILE:she_runtime>" -o "${SHEC_S2_EXE}" ${SHE_SYS_LIBS}
        COMMAND "${SHEC_S2_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${CMAKE_CURRENT_BINARY_DIR}/shec_s3" --emit-ll
        COMMAND "${CMAKE_COMMAND}" -E compare_files "${SHEC_S2_LL}" "${SHEC_S3_LL}"
        COMMAND "${CMAKE_COMMAND}" -E rm -f "${SHEC_S2_EXE}" "${SHEC_S2_LL}" "${SHEC_S2_OBJ}" "${SHEC_S3_LL}"
        DEPENDS shec_bin
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Verifying Stage 2 == Stage 3 bootstrap (musl static)"
        VERBATIM
    )
else()
    add_custom_target(bootstrap
        COMMAND "${SHEC_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${CMAKE_CURRENT_BINARY_DIR}/shec_s2" --emit-ll
        COMMAND "${CMAKE_C_COMPILER}" -O0 -Wno-override-module
            "${SHEC_S2_LL}" "$<TARGET_FILE:she_runtime>" -o "${SHEC_S2_EXE}" ${SHE_SYS_LIBS}
        COMMAND "${SHEC_S2_EXE}" build "${CMAKE_CURRENT_SOURCE_DIR}/selfhost/shec.she" -o "${CMAKE_CURRENT_BINARY_DIR}/shec_s3" --emit-ll
        COMMAND "${CMAKE_COMMAND}" -E compare_files "${SHEC_S2_LL}" "${SHEC_S3_LL}"
        COMMAND "${CMAKE_COMMAND}" -E rm -f "${SHEC_S2_EXE}" "${SHEC_S2_LL}" "${SHEC_S3_LL}"
        DEPENDS shec_bin
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Verifying Stage 2 == Stage 3 bootstrap"
        VERBATIM
    )
endif()

# Test suite
add_custom_target(test
    COMMAND bash "${CMAKE_CURRENT_SOURCE_DIR}/test/run_tests.sh" "${SHEC_EXE}"
    DEPENDS shec_bin
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Running compiler and stdlib test suite"
    VERBATIM
)

# Documentation generator
add_custom_target(docs
    COMMAND "${SHEC_EXE}" run "${CMAKE_CURRENT_SOURCE_DIR}/tools/docgen.she"
    DEPENDS shec_bin
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Generating stdlib API docs"
    VERBATIM
)

# Install rules
install(PROGRAMS "${SHEC_EXE}" "${SHE_LSP_EXE}" DESTINATION bin)
install(TARGETS she_runtime ARCHIVE DESTINATION lib/she)
install(FILES ${SHE_STD_SRCS} "${CMAKE_CURRENT_SOURCE_DIR}/std/she_imgui.cpp" DESTINATION lib/she/std)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/std/external" DESTINATION lib/she/std
    PATTERN ".git*" EXCLUDE
    PATTERN ".DS_Store" EXCLUDE
)
