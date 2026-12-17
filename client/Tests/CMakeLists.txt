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
    Net_tests.cpp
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
)

include(GoogleTest)
gtest_discover_tests(wow_tests)