# Testes do projeto WoW 3.3.5a
# Objetivo: 98%+ de cobertura de código

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)

# Para Windows: evitar instalar em sistema
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Testes de unidade para componentes específicos
add_executable(wow_tests
    WorldClient_tests.cpp
    WowServices_tests.cpp
    Game_tests.cpp
    Game_time_tests.cpp
    Net_tests.cpp
    Object_tests.cpp
    WowSvcs_tests.cpp
    Base_tests.cpp
    Movement_tests.cpp
)

target_include_directories(wow_tests PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(wow_tests PRIVATE
    GTest::gtest_main
    GTest::gtest
    Base
    WowServices
    WorldClient
    Game
    Net
    Object
    WowSvcs
    ObjectAlloc
    Services
)

# Habilitar cobertura para SonarQube (MSVC)
if (MSVC AND CMAKE_BUILD_TYPE STREQUAL "Coverage")
    # Flags para cobertura MSVC
    target_compile_options(wow_tests PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_link_options(wow_tests PRIVATE /PROFILE)
    target_compile_definitions(wow_tests PRIVATE _DEBUG)
    
    # Cobertura para todas as bibliotecas testadas
    target_compile_options(Base PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(WowServices PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(WorldClient PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(Game PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(Net PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(Object PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(WowSvcs PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(ObjectAlloc PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
    target_compile_options(Services PRIVATE /Od /Zi /DEBUG:FULL /PROFILE)
endif()

include(GoogleTest)
gtest_discover_tests(wow_tests)

# Custom target para execução de testes com cobertura
add_custom_target(run_tests
    COMMAND wow_tests
    DEPENDS wow_tests
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    COMMENT "Running unit tests..."
)

# Alvo para cobertura - gera relatório de cobertura MSVC
if (MSVC AND CMAKE_BUILD_TYPE STREQUAL "Coverage")
    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E echo "Generating coverage data..."
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/coverage
        COMMENT "Generating coverage report..."
        DEPENDS run_tests
    )
endif()