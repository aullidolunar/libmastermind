# cmake -S . -B build
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -G Ninja

cmake_minimum_required(VERSION 3.23)

project(Mastermind VERSION "1.0.0.7" LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 1. Configuración de flags de compilador (Debe ir ANTES de los targets)
include(CheckCCompilerFlag)
set(EXTRA_ARGS "")

if(CMAKE_BUILD_TYPE STREQUAL "Release")
  if(MSVC)
    check_c_compiler_flag("/Gw" HAS_GW)
    if(HAS_GW)
      list(APPEND EXTRA_ARGS "/Gw")
    endif()
  else()
    check_c_compiler_flag("-fno-plt" HAS_NO_PLT)
    if(HAS_NO_PLT)
      list(APPEND EXTRA_ARGS "-fno-plt")
    endif()
  endif()
endif()

# 2. Inicializar fuentes y procesar subdirectorios
set(LIB_SOURCES "")
add_subdirectory(lib)

set(BIN_SOURCES "")
add_subdirectory(bin)

# 3. Crear la Librería Compartida (MastermindEngine)
add_library(MastermindEngine SHARED ${LIB_SOURCES})

# Añadir flags y la macro -DBUILDING_MASTERMIND_LIB
target_compile_options(MastermindEngine PRIVATE ${EXTRA_ARGS})
target_compile_definitions(MastermindEngine PRIVATE BUILDING_MASTERMIND_LIB)

# Directorios de inclusión para la librería
target_include_directories(MastermindEngine PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/lib"
  "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)

install(TARGETS MastermindEngine DESTINATION lib)

# 4. Configurar el Nombre del Ejecutable
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  set(PROGRAM_EXECUTABLE "${PROJECT_NAME}_release")
else()
  set(PROGRAM_EXECUTABLE "${PROJECT_NAME}_debug")
endif()

# 5. Crear el Ejecutable y Vincularlo
add_executable(${PROGRAM_EXECUTABLE} ${BIN_SOURCES})
target_link_libraries(${PROGRAM_EXECUTABLE} PRIVATE MastermindEngine)

# Flags específicos del ejecutable
target_compile_options(${PROGRAM_EXECUTABLE} PRIVATE ${EXTRA_ARGS})
install(TARGETS ${PROGRAM_EXECUTABLE} DESTINATION bin)

# 6. Optimizaciones de Release (LTO/IPO y Strip)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
  # LTO / IPO para ambos targets
  include(CheckIPOSupported)
  check_ipo_supported(RESULT supported OUTPUT ipo_error)
  if(supported)
    set_target_properties(MastermindEngine PROPERTIES INTERPROCEDURAL_OPTIMIZATION ON)
    set_target_properties(${PROGRAM_EXECUTABLE} PROPERTIES INTERPROCEDURAL_OPTIMIZATION ON)
  endif()

  # Strip / Optimizaciones de enlazado
  if(MSVC)
    set_property(TARGET ${PROGRAM_EXECUTABLE} APPEND_STRING PROPERTY LINK_FLAGS " /OPT:REF /OPT:ICF")
  else()
    check_c_compiler_flag("-s" HAS_STRIP)
    if(HAS_STRIP)
      target_link_options(${PROGRAM_EXECUTABLE} PRIVATE "-s")
    endif()
  endif()
endif()

# Creamos el target 'run'
add_custom_target(run
  COMMAND $<TARGET_FILE:${PROGRAM_EXECUTABLE}>
  WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
  DEPENDS ${PROGRAM_EXECUTABLE}
  COMMENT "Ejecutar binario"
  USES_TERMINAL
  VERBATIM)

# Creamos nuestro "dist":
find_program(7Z_EXE NAMES 7z 7za)
find_program(PYTHON_EXE NAMES python python3)

if(7Z_EXE AND PYTHON_EXE)
  get_filename_component(PARENT_DIR "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
  get_filename_component(PROJECT_DIR "${CMAKE_CURRENT_SOURCE_DIR}" NAME)

  set(MYFILES lib bin .clangd .gitignore meson.build packer.py CMakeLists.txt ty.toml README.md libmastermind.jpg)

  set(PACKAGE_NAME "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-${PROJECT_VERSION}.7z")

  add_custom_target(pack
    COMMAND ${PYTHON_EXE}
    "${CMAKE_CURRENT_SOURCE_DIR}/packer.py"
    "${7Z_EXE}"
    "${PACKAGE_NAME}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    ${MYFILES}
    DEPENDS ${PROGRAM_EXECUTABLE}
    COMMENT "Ejecutando script de empaquetado con Python y 7z..."
  )
endif()
